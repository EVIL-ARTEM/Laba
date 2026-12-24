#include <libpq-fe.h>

#include <clocale>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

//SELECT - Выбор данных
// Выполняем SELECT и выводим таблицу. При ошибке возвращаем false.
bool runQuery(PGconn* conn, const string& sql,
              const vector<string>& params = {}) {
    // Готовим массив указателей на строки для библиотеки libpq.
    vector<const char*> values;
    for (const string& param : params) values.push_back(param.c_str());

    // Передаём значения отдельно от SQL. Первый параметр соответствует $1.
    PGresult* result = PQexecParams(
        conn, sql.c_str(), static_cast<int>(values.size()), nullptr,
        values.empty() ? nullptr : values.data(), nullptr, nullptr, 0);

    // Для SELECT ожидаем PGRES_TUPLES_OK, даже если строк нет.
    if (PQresultStatus(result) != PGRES_TUPLES_OK) {
        cerr << "Ошибка запроса: " << PQresultErrorMessage(result);
        // Освобождаем память, выделенную под результат запроса.
        PQclear(result);
        return false;
    }

    // Получаем количество столбцов и строк результата.
    const int columns = PQnfields(result);
    const int rows = PQntuples(result);

    // PQfname возвращает название столбца для заголовка таблицы.
    for (int col = 0; col < columns; ++col) {
        if (col > 0) cout << " | ";
        cout << PQfname(result, col);
    }
    cout << '\n';

    // PQgetvalue возвращает значение ячейки по номеру строки и столбца.
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (col > 0) cout << " | ";
            cout << PQgetvalue(result, row, col);
        }
        cout << '\n';
    }

    cout << "Строк: " << rows << "\n\n";
    // Освобождаем память, выделенную под результат запроса.
    PQclear(result);
    return true;
}

// Показываем доступные запросы и предлагаем выбрать номер.
void printMenu() {
    cout << "=== Магазин автозапчастей ===\n"
         << "1. Каталог запчастей\n"
         << "2. Поиск по названию\n"
         << "3. Маленький остаток на складе\n"
         << "4. История продаж\n"
         << "5. Выручка по запчастям\n"
         << "6. Покупки клиентов\n"
         << "7. Количество запчастей по категориям\n"
         << "8. Поставщики без запчастей\n"
         << "9. Запчасти дороже средней цены\n"
         << "10. Выручка по месяцам\n"
         << "0. Выход\n"
         << "Выберите запрос: ";
}

// Подключаемся к PostgreSQL и выполняем выбранные запросы до выхода.
int main(int argc, char* argv[]) {
    // Используем настройки языка и региона из окружения.
    setlocale(LC_ALL, "");

    const string connectionInfo = argc > 1
        ? argv[1]
        : "host=localhost port=5432 dbname=autoparts user=student";

    // Открываем соединение с базой и проверяем его состояние.
    PGconn* conn = PQconnectdb(connectionInfo.c_str());
    if (PQstatus(conn) != CONNECTION_OK) {
        cerr << "Не удалось подключиться к PostgreSQL: "
             << PQerrorMessage(conn);
        // Закрываем соединение и освобождаем его ресурсы.
        PQfinish(conn);
        return 1;
    }

    cout << "Подключение к базе " << PQdb(conn) << " установлено.\n\n";

    while (true) {
        printMenu();
        string choice;
        // При завершении ввода выходим из цикла.
        if (!getline(cin, choice)) break;

        if (choice == "0") break;

        if (choice == "1") {
            //FROM	Из какой таблицы получаем данные
            // INNER JOIN добавляет к запчасти её категорию и поставщика
            //AS	Задание псевдонима
            runQuery(conn, R"SQL(
                SELECT p.article AS "Артикул", p.name AS "Запчасть",
                       c.name AS "Категория", s.name AS "Поставщик",
                       p.price AS "Цена", p.stock AS "Остаток"
                
                FROM parts p 
                INNER JOIN categories c ON c.category_id = p.category_id
                INNER JOIN suppliers s ON s.supplier_id = p.supplier_id
                ORDER BY p.part_id
            )SQL");
        } else if (choice == "2") {
            cout << "Введите часть названия: ";
            string fragment;
            getline(cin, fragment);
            // ILIKE ищет без учёта регистра. Знаки % допускают любой текст по краям
            //WHERE	Фильтрация строк
            //ORDER BY	Сортировка
            runQuery(conn, R"SQL(
                SELECT p.article AS "Артикул", p.name AS "Запчасть",
                       p.price AS "Цена", p.stock AS "Остаток"
                FROM parts p
                WHERE p.name ILIKE $1
                ORDER BY p.name
            )SQL", {"%" + fragment + "%"});
        } else if (choice == "3") {
            cout << "Показать остаток меньше: ";
            string limit;
            getline(cin, limit);
            try {
                // Проверяем, что порог остатка не отрицательный.
                if (stoi(limit) < 0) throw invalid_argument("negative");
                // Приводим $1 к целому числу и выбираем остатки строго ниже порога.
                runQuery(conn, R"SQL(
                    SELECT article AS "Артикул", name AS "Запчасть",
                           stock AS "Остаток"
                    FROM parts
                    WHERE stock < $1::integer
                    ORDER BY stock, name
                )SQL", {limit});
            } catch (const exception&) {
                cout << "Нужно ввести неотрицательное целое число.\n\n";
            }
        } else if (choice == "4") {
            // Для каждой продажи находим клиента и деталь. Сумма равна количеству, умноженному на цену.
            runQuery(conn, R"SQL(
                SELECT sa.sale_date AS "Дата", cu.full_name AS "Клиент",
                       p.name AS "Запчасть", sa.quantity AS "Количество",
                       sa.quantity * p.price AS "Сумма"
                FROM sales sa
                INNER JOIN parts p ON p.part_id = sa.part_id
                INNER JOIN customers cu ON cu.customer_id = sa.customer_id
                ORDER BY sa.sale_date, sa.sale_id
            )SQL");
        } else if (choice == "5") {
            // Группируем продажи по деталям. HAVING(фильтрация) оставляет группы с выручкой выше 1000.
            //DESC	фильтрация По убыванию
            //GROUP BY	Группировка строк
            runQuery(conn, R"SQL(
                SELECT p.name AS "Запчасть", SUM(sa.quantity) AS "Продано",
                       SUM(sa.quantity * p.price) AS "Выручка"
                FROM sales sa
                INNER JOIN parts p ON p.part_id = sa.part_id
                GROUP BY p.part_id, p.name
                HAVING SUM(sa.quantity * p.price) > 1000
                ORDER BY "Выручка" DESC
            )SQL");
        } else if (choice == "6") {
            // LEFT JOIN сохраняет клиентов без покупок. COALESCE заменяет NULL на ноль.
            runQuery(conn, R"SQL(
                SELECT cu.full_name AS "Клиент", COUNT(sa.sale_id) AS "Покупок",
                       COALESCE(SUM(sa.quantity * p.price), 0) AS "Потрачено"
                FROM customers cu
                LEFT JOIN sales sa ON sa.customer_id = cu.customer_id
                LEFT JOIN parts p ON p.part_id = sa.part_id
                GROUP BY cu.customer_id, cu.full_name
                ORDER BY "Потрачено" DESC, cu.full_name
            )SQL");
        } else if (choice == "7") {
            // Считаем позиции каталога в каждой категории, включая пустые категории.
            runQuery(conn, R"SQL(
                SELECT c.name AS "Категория",
                       COUNT(p.part_id) AS "Количество запчастей"
                FROM categories c
                LEFT JOIN parts p ON p.category_id = c.category_id
                GROUP BY c.category_id, c.name
                ORDER BY c.category_id
            )SQL");
        } else if (choice == "8") {
            // Если у поставщика нет деталей, после LEFT JOIN поле p.part_id равно NULL.
            //IS NULL	Проверка отсутствия значения
            runQuery(conn, R"SQL(
                SELECT s.name AS "Поставщик", s.phone AS "Телефон"
                FROM suppliers s
                LEFT JOIN parts p ON p.supplier_id = s.supplier_id
                WHERE p.part_id IS NULL
            )SQL");
        } else if (choice == "9") {
            // Подзапрос вычисляет среднюю цену всех деталей. Выбираем те, что дороже.
            runQuery(conn, R"SQL(
                SELECT article AS "Артикул", name AS "Запчасть",
                       price AS "Цена"
                FROM parts
                WHERE price > (SELECT AVG(price) FROM parts)
                ORDER BY price DESC
            )SQL");
        } else if (choice == "10") {
            // DATE_TRUNC объединяет даты по месяцам, SUM считает выручку, TO_CHAR задаёт вид даты.
            runQuery(conn, R"SQL(
                SELECT TO_CHAR(DATE_TRUNC('month', sa.sale_date), 'YYYY-MM')
                       AS "Месяц",
                       SUM(sa.quantity * p.price) AS "Выручка"
                FROM sales sa
                INNER JOIN parts p ON p.part_id = sa.part_id
                GROUP BY DATE_TRUNC('month', sa.sale_date)
                ORDER BY DATE_TRUNC('month', sa.sale_date)
            )SQL");
        } else {
            cout << "Неизвестный пункт меню.\n\n";
        }
    }

    // Закрываем соединение и освобождаем его ресурсы.
    PQfinish(conn);
    cout << "Работа завершена.\n";
    return 0;
}
