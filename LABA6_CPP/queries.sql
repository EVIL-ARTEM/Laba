-- 1. Каталог запчастей с категориями и поставщиками (INNER JOIN)
SELECT p.article AS "Артикул", p.name AS "Запчасть",
       c.name AS "Категория", s.name AS "Поставщик",
       p.price AS "Цена", p.stock AS "Остаток"
FROM parts p
INNER JOIN categories c ON c.category_id = p.category_id
INNER JOIN suppliers s ON s.supplier_id = p.supplier_id
ORDER BY p.part_id;

-- 2. Поиск запчасти по фрагменту названия (WHERE, ILIKE)
SELECT p.article AS "Артикул", p.name AS "Запчасть",
       p.price AS "Цена", p.stock AS "Остаток"
FROM parts p
WHERE p.name ILIKE '%фильтр%'
ORDER BY p.name;

-- 3. Запчасти с остатком меньше пяти (WHERE)
SELECT article AS "Артикул", name AS "Запчасть", stock AS "Остаток"
FROM parts
WHERE stock < 5
ORDER BY stock, name;

-- 4. История продаж с клиентами и суммами (INNER JOIN)
SELECT sa.sale_date AS "Дата", cu.full_name AS "Клиент",
       p.name AS "Запчасть", sa.quantity AS "Количество",
       sa.quantity * p.price AS "Сумма"
FROM sales sa
INNER JOIN parts p ON p.part_id = sa.part_id
INNER JOIN customers cu ON cu.customer_id = sa.customer_id
ORDER BY sa.sale_date, sa.sale_id;

-- 5. Выручка по каждой проданной запчасти (SUM, GROUP BY, HAVING)
SELECT p.name AS "Запчасть", SUM(sa.quantity) AS "Продано",
       SUM(sa.quantity * p.price) AS "Выручка"
FROM sales sa
INNER JOIN parts p ON p.part_id = sa.part_id
GROUP BY p.part_id, p.name
HAVING SUM(sa.quantity * p.price) > 1000
ORDER BY "Выручка" DESC;

-- 6. Сумма покупок каждого клиента, включая клиентов без покупок (LEFT JOIN)
SELECT cu.full_name AS "Клиент", COUNT(sa.sale_id) AS "Покупок",
       COALESCE(SUM(sa.quantity * p.price), 0) AS "Потрачено"
FROM customers cu
LEFT JOIN sales sa ON sa.customer_id = cu.customer_id
LEFT JOIN parts p ON p.part_id = sa.part_id
GROUP BY cu.customer_id, cu.full_name
ORDER BY "Потрачено" DESC, cu.full_name;

-- 7. Количество наименований в каждой категории (LEFT JOIN, COUNT)
SELECT c.name AS "Категория", COUNT(p.part_id) AS "Количество запчастей"
FROM categories c
LEFT JOIN parts p ON p.category_id = c.category_id
GROUP BY c.category_id, c.name
ORDER BY c.category_id;

-- 8. Поставщики, которые ещё не поставили запчасти (LEFT JOIN, IS NULL)
SELECT s.name AS "Поставщик", s.phone AS "Телефон"
FROM suppliers s
LEFT JOIN parts p ON p.supplier_id = s.supplier_id
WHERE p.part_id IS NULL;

-- 9. Запчасти дороже средней цены (подзапрос)
SELECT article AS "Артикул", name AS "Запчасть", price AS "Цена"
FROM parts
WHERE price > (SELECT AVG(price) FROM parts)
ORDER BY price DESC;

-- 10. Выручка по месяцам (DATE_TRUNC, SUM, GROUP BY)
SELECT TO_CHAR(DATE_TRUNC('month', sa.sale_date), 'YYYY-MM') AS "Месяц",
       SUM(sa.quantity * p.price) AS "Выручка"
FROM sales sa
INNER JOIN parts p ON p.part_id = sa.part_id
GROUP BY DATE_TRUNC('month', sa.sale_date)
ORDER BY DATE_TRUNC('month', sa.sale_date);
