# ЛР6. База данных магазина автозапчастей

Простая консольная программа на C++17. Подключение к PostgreSQL выполняется через libpq. В базе пять связанных таблиц и тестовые данные. В меню доступны десять различных запросов.

## Файлы

- `main.cpp` — программа с консольным меню;
- `schema.sql` — создание таблиц и заполнение тестовыми данными;
- `queries.sql` — те же десять запросов отдельным файлом;
- `Makefile` — сборка программы;
- `output.txt` — результат тестового запуска.

## Установка в Ubuntu

```bash
sudo apt update
sudo apt install g++ make libpq-dev postgresql postgresql-client
```

## Создание базы

Команды ниже создают учебного пользователя `student` с паролем `student` и базу `autoparts`:

```bash
sudo -u postgres psql -c "CREATE USER student WITH PASSWORD 'student';"
sudo -u postgres createdb -O student autoparts
psql "host=localhost port=5432 dbname=autoparts user=student password=student" -f schema.sql
```

Если пользователь или база уже созданы, первые две команды повторно выполнять не нужно. Для полного пересоздания таблиц достаточно снова выполнить `schema.sql`.

## Сборка и запуск

```bash
make
./autoparts "host=localhost port=5432 dbname=autoparts user=student password=student"
```

Если на компьютере используется другой пользователь, пароль, адрес или порт, их нужно изменить в строке подключения. Без аргумента программа пытается подключиться как `student` к `localhost:5432/autoparts` без пароля.

После запуска выбирается пункт меню от 1 до 10. Пункт 0 завершает работу. Во втором запросе вводится любой фрагмент названия, например `фильтр`. В третьем запросе вводится граница остатка, например `5`.

Отдельно все запросы можно посмотреть в PostgreSQL:

```bash
psql "host=localhost port=5432 dbname=autoparts user=student password=student" -f queries.sql
```

## Структура базы

- `categories` — категории запчастей;
- `suppliers` — поставщики;
- `parts` — каталог, цена и остаток;
- `customers` — клиенты;
- `sales` — продажи запчастей клиентам.

Связи: `parts.category_id → categories.category_id`, `parts.supplier_id → suppliers.supplier_id`, `sales.part_id → parts.part_id`, `sales.customer_id → customers.customer_id`.
