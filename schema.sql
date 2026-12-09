DROP TABLE IF EXISTS order_items CASCADE;
DROP TABLE IF EXISTS orders CASCADE;
DROP TABLE IF EXISTS menu_items CASCADE;
DROP TABLE IF EXISTS clients CASCADE;
DROP TABLE IF EXISTS categories CASCADE;

CREATE TABLE categories (
    id      SERIAL PRIMARY KEY,
    name    VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE menu_items (
    id          SERIAL PRIMARY KEY,
    name        VARCHAR(100) NOT NULL,
    price       NUMERIC(10,2) NOT NULL CHECK (price >= 0),
    category_id INT NOT NULL REFERENCES categories(id) ON DELETE RESTRICT,
    available   BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE clients (
    id      SERIAL PRIMARY KEY,
    name    VARCHAR(100) NOT NULL,
    phone   VARCHAR(20) NOT NULL UNIQUE
);

CREATE TABLE orders (
    id          SERIAL PRIMARY KEY,
    client_id   INT NOT NULL REFERENCES clients(id) ON DELETE CASCADE,
    order_date  TIMESTAMP NOT NULL DEFAULT NOW(),
    status      VARCHAR(20) NOT NULL DEFAULT 'new'
                CHECK (status IN ('new', 'cooking', 'ready', 'paid', 'cancelled'))
);

CREATE TABLE order_items (
    id          SERIAL PRIMARY KEY,
    order_id    INT NOT NULL REFERENCES orders(id) ON DELETE CASCADE,
    item_id     INT NOT NULL REFERENCES menu_items(id) ON DELETE RESTRICT,
    quantity    INT NOT NULL CHECK (quantity > 0)
);

-- Тестовые данные
INSERT INTO categories (name) VALUES
    ('Напитки'), ('Горячее'), ('Десерты'), ('Салаты');

INSERT INTO menu_items (name, price, category_id, available) VALUES
    ('Эспрессо',        120.00, 1, TRUE),
    ('Капучино',        180.00, 1, TRUE),
    ('Чай чёрный',       90.00, 1, TRUE),
    ('Борщ',            350.00, 2, TRUE),
    ('Паста карбонара', 450.00, 2, TRUE),
    ('Стейк',           900.00, 2, TRUE),
    ('Тирамису',        250.00, 3, TRUE),
    ('Чизкейк',         220.00, 3, TRUE),
    ('Цезарь',          300.00, 4, TRUE),
    ('Греческий',       280.00, 4, FALSE);

INSERT INTO clients (name, phone) VALUES
    ('Иванов Иван',      '+79000000001'),
    ('Петрова Анна',     '+79000000002'),
    ('Сидоров Олег',     '+79000000003');

INSERT INTO orders (client_id, status) VALUES
    (1, 'paid'),
    (2, 'ready'),
    (1, 'new'),
    (3, 'cancelled');

INSERT INTO order_items (order_id, item_id, quantity) VALUES
    (1, 1, 2), (1, 7, 1),       -- Иванов: 2 эспрессо, тирамису
    (2, 2, 1), (2, 5, 1),       -- Петрова: капучино, паста
    (3, 4, 1), (3, 3, 2),       -- Иванов: борщ, 2 чая
    (4, 6, 1);                  -- Сидоров: стейк