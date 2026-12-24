-- Выполняется в базе autoparts: psql -d autoparts -f schema.sql

DROP TABLE IF EXISTS sales;
DROP TABLE IF EXISTS parts;
DROP TABLE IF EXISTS customers;
DROP TABLE IF EXISTS categories;
DROP TABLE IF EXISTS suppliers;

CREATE TABLE categories (
    category_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE
);

CREATE TABLE suppliers (
    supplier_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    phone VARCHAR(30) NOT NULL
);

CREATE TABLE customers (
    customer_id SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    phone VARCHAR(30) NOT NULL
);

CREATE TABLE parts (
    part_id SERIAL PRIMARY KEY,
    article VARCHAR(30) NOT NULL UNIQUE,
    name VARCHAR(100) NOT NULL,
    category_id INTEGER NOT NULL REFERENCES categories(category_id)
        ON DELETE RESTRICT,
    supplier_id INTEGER NOT NULL REFERENCES suppliers(supplier_id)
        ON DELETE RESTRICT,
    price NUMERIC(10, 2) NOT NULL CHECK (price >= 0),
    stock INTEGER NOT NULL CHECK (stock >= 0)
);

CREATE TABLE sales (
    sale_id SERIAL PRIMARY KEY,
    part_id INTEGER NOT NULL REFERENCES parts(part_id)
        ON DELETE RESTRICT,
    customer_id INTEGER NOT NULL REFERENCES customers(customer_id)
        ON DELETE RESTRICT,
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    sale_date DATE NOT NULL DEFAULT CURRENT_DATE
);

INSERT INTO categories (name) VALUES
    ('Тормозная система'),
    ('Двигатель'),
    ('Подвеска'),
    ('Фильтры'),
    ('Электрооборудование'),
    ('Расходные материалы');

INSERT INTO suppliers (name, phone) VALUES
    ('АвтоДеталь', '+7-383-100-10-01'),
    ('ЗапчастьСервис', '+7-383-100-10-02'),
    ('МоторПоставка', '+7-383-100-10-03'),
    ('ТехноСклад', '+7-383-100-10-04'),
    ('Резерв-Деталь', '+7-383-100-10-05');

INSERT INTO customers (full_name, phone) VALUES
    ('Иванов Алексей Сергеевич', '+7-913-200-20-01'),
    ('Петрова Мария Игоревна', '+7-913-200-20-02'),
    ('Смирнов Дмитрий Олегович', '+7-913-200-20-03'),
    ('Кузнецова Анна Павловна', '+7-913-200-20-04'),
    ('Волков Игорь Андреевич', '+7-913-200-20-05'),
    ('Соколова Елена Юрьевна', '+7-913-200-20-06');

INSERT INTO parts (article, name, category_id, supplier_id, price, stock) VALUES
    ('BR-001', 'Тормозные колодки', 1, 1, 2450.00, 12),
    ('BR-002', 'Тормозной диск', 1, 2, 3890.50, 5),
    ('EN-001', 'Свеча зажигания', 2, 1, 450.00, 40),
    ('EN-002', 'Ремень ГРМ', 2, 3, 1650.00, 4),
    ('SU-001', 'Амортизатор передний', 3, 2, 3200.00, 6),
    ('SU-002', 'Шаровая опора', 3, 3, 980.00, 8),
    ('FL-001', 'Масляный фильтр', 4, 1, 550.00, 25),
    ('FL-002', 'Воздушный фильтр', 4, 4, 780.00, 0),
    ('EL-001', 'Аккумулятор', 5, 4, 7200.00, 3),
    ('EL-002', 'Генератор', 5, 2, 12500.00, 2);

INSERT INTO sales (part_id, customer_id, quantity, sale_date) VALUES
    (1, 1, 1, '2026-11-03'),
    (7, 2, 2, '2026-11-05'),
    (3, 1, 4, '2026-11-12'),
    (9, 3, 1, '2026-11-20'),
    (2, 4, 1, '2026-12-01'),
    (5, 2, 2, '2026-12-02'),
    (7, 1, 1, '2026-12-04'),
    (4, 5, 1, '2026-12-06'),
    (1, 3, 2, '2026-12-08'),
    (6, 4, 2, '2026-12-10'),
    (10, 5, 1, '2026-12-12'),
    (8, 2, 2, '2026-12-15');
