#include <iostream>
#include <string>
#include <pqxx/pqxx>

using namespace std;

const string CONN_STR =
    "host=localhost port=5432 dbname=cafe_db user=postgres password=postgres";

// Функция для выполнения запроса и вывода результата
void executeQuery(const string& sql) {
    try {
        pqxx::connection conn(CONN_STR);
        pqxx::work tx(conn);
        pqxx::result r = tx.exec(sql);
        tx.commit();

        if (r.empty()) {
            cout << "OK. Rows affected: " << r.affected_rows() << "\n";
            return;
        }

        // Печатаем заголовки
        for (auto col : r.columns()) cout << col.name() << "\t";
        cout << "\n";

        // Печатаем строки
        for (auto row : r) {
            for (auto field : row) cout << field.c_str() << "\t";
            cout << "\n";
        }
    } catch (const exception& e) {
        cerr << "SQL ERROR: " << e.what() << "\n";
    }
}

int main() {
    cout << "=== Кафе. Меню и заказы ===\n";
    cout << "1. Все доступные блюда с ценами\n";
    cout << "2. Средний чек по клиентам\n";
    cout << "3. Топ-3 блюда по количеству заказов\n";
    cout << "4. Клиенты без оплаченных заказов\n";
    cout << "5. Заказы со статусом и суммой > 200\n";
    cout << "6. SQL-инъекция: всегда TRUE\n";
    cout << "7. SQL-инъекция: UNION (кража телефонов)\n";
    cout << "8. SQL-инъекция: DROP TABLE\n";
    cout << "9. SQL-инъекция: обход пароля\n";
    cout << "10. Защита: параметризованный запрос\n";
    cout << "0. Выход\n";

    int choice;
    while (true) {
        cout << "\nВведите номер запроса (0-10): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Выход.\n";
            break;
        }

        switch (choice) {
        case 1:
            cout << "\n--- 1. Все доступные блюда с ценами ---\n";
            executeQuery(
                "SELECT m.name, c.name AS category, m.price "
                "FROM menu_items m "
                "JOIN categories c ON c.id = m.category_id "
                "WHERE m.available = TRUE "
                "ORDER BY c.name, m.price DESC;"
            );
            break;

        case 2:
            cout << "\n--- 2. Средний чек по клиентам ---\n";
            executeQuery(
                "SELECT cl.name, COUNT(o.id) AS orders_count, "
                "       COALESCE(SUM(oi.quantity * mi.price), 0) AS total_spent, "
                "       COALESCE(AVG(oi.quantity * mi.price), 0) AS avg_check "
                "FROM clients cl "
                "LEFT JOIN orders o ON o.client_id = cl.id AND o.status = 'paid' "
                "LEFT JOIN order_items oi ON oi.order_id = o.id "
                "LEFT JOIN menu_items mi ON mi.id = oi.item_id "
                "GROUP BY cl.id, cl.name "
                "ORDER BY total_spent DESC;"
            );
            break;

        case 3:
            cout << "\n--- 3. Топ-3 блюда по количеству заказов ---\n";
            executeQuery(
                "SELECT mi.name, SUM(oi.quantity) AS total_ordered "
                "FROM menu_items mi "
                "JOIN order_items oi ON oi.item_id = mi.id "
                "JOIN orders o ON o.id = oi.order_id "
                "WHERE o.status <> 'cancelled' "
                "GROUP BY mi.id, mi.name "
                "ORDER BY total_ordered DESC "
                "LIMIT 3;"
            );
            break;

        case 4:
            cout << "\n--- 4. Клиенты без оплаченных заказов ---\n";
            executeQuery(
                "SELECT cl.name, cl.phone "
                "FROM clients cl "
                "WHERE cl.id NOT IN ("
                "  SELECT client_id FROM orders WHERE status = 'paid'"
                ") ORDER BY cl.name;"
            );
            break;

        case 5:
            cout << "\n--- 5. Заказы со статусом и суммой > 200 ---\n";
            executeQuery(
                "SELECT o.id, cl.name, o.status, "
                "       SUM(oi.quantity * mi.price) AS total "
                "FROM orders o "
                "JOIN clients cl ON cl.id = o.client_id "
                "JOIN order_items oi ON oi.order_id = o.id "
                "JOIN menu_items mi ON mi.id = oi.item_id "
                "GROUP BY o.id, cl.name, o.status "
                "HAVING SUM(oi.quantity * mi.price) > 200 "
                "ORDER BY total DESC;"
            );
            break;

        case 6:
            cout << "\n--- 6. SQL-инъекция: всегда TRUE ---\n";
            {
                string userInput = "' OR '1'='1";
                string sql = "SELECT name, price FROM menu_items WHERE name = '" + userInput + "';";
                cout << "Запрос: " << sql << "\n";
                executeQuery(sql);
            }
            break;

        case 7:
            cout << "\n--- 7. SQL-инъекция: UNION ---\n";
            {
                string userInput = "' UNION SELECT name, phone FROM clients --";
                string sql = "SELECT name, price::text FROM menu_items WHERE name = '" + userInput + "';";
                cout << "Запрос: " << sql << "\n";
                executeQuery(sql);
            }
            break;

        case 8:
            cout << "\n--- 8. SQL-инъекция: DROP TABLE ---\n";
            {
                string userInput = "'; DROP TABLE order_items; --";
                string sql = "SELECT name FROM menu_items WHERE name = '" + userInput + "';";
                cout << "Запрос: " << sql << "\n";
                executeQuery(sql);
            }
            break;

        case 9:
            cout << "\n--- 9. SQL-инъекция: обход пароля ---\n";
            {
                string userInput = "admin' --";
                string sql = "SELECT name FROM clients WHERE phone = '" + userInput + "';";
                cout << "Запрос: " << sql << "\n";
                executeQuery(sql);
            }
            break;

        case 10:
            cout << "\n--- 10. Защита: параметризованный запрос ---\n";
            try {
                pqxx::connection conn(CONN_STR);
                pqxx::work tx(conn);
                string safeInput = "' OR '1'='1";
                pqxx::result r = tx.exec_params(
                    "SELECT name, price FROM menu_items WHERE name = $1;",
                    safeInput
                );
                tx.commit();
                cout << "Защищено. Найдено строк: " << r.size() << "\n";
            } catch (const exception& e) {
                cerr << "SQL ERROR: " << e.what() << "\n";
            }
            break;

        default:
            cout << "Неверный номер. Введите от 0 до 10.\n";
            break;
        }
    }

    return 0;
}