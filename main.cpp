#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <stdexcept>
#include <pqxx/pqxx>
using namespace std;

const string CONN_STR =
    "host=localhost port=5432 dbname=cafe_db user=postgres";

const string QUERIES_DIR = "queries/";

struct QueryInfo {
    string title;
    string file;
    bool showSql;
};

const map<int, QueryInfo> QUERIES = {
    {1, {"Все доступные блюда с ценами",          "01_menu.sql",            false}},
    {2, {"Средний чек по клиентам",               "02_avg_check.sql",       false}},
    {3, {"Топ-3 блюда по количеству заказов",     "03_top3.sql",            false}},
    {4, {"Клиенты без оплаченных заказов",        "04_no_paid.sql",         false}},
    {5, {"Заказы со статусом и суммой > 200",     "05_orders_over_200.sql", false}},
    {6, {"SQL-инъекция: всегда TRUE",             "06_inj_always_true.sql", true}},
    {7, {"SQL-инъекция: UNION (кража телефонов)", "07_inj_union.sql",       true}},
    {8, {"SQL-инъекция: DROP TABLE",              "08_inj_drop.sql",        true}},
    {9, {"SQL-инъекция: обход пароля",            "09_inj_bypass.sql",      true}},
};

string readQueryFile(const string& fileName) {
    ifstream in(QUERIES_DIR + fileName);
    if (!in) {
        throw runtime_error("Не удалось открыть файл: " + QUERIES_DIR + fileName);
    }
    stringstream buf;
    buf << in.rdbuf();
    return buf.str();
}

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

        const pqxx::row& firstRow = r[0];
        for (std::size_t c = 0; c < firstRow.size(); ++c) {
            cout << firstRow[c].name() << "\t";
        }
        cout << "\n";

        for (std::size_t i = 0; i < r.size(); ++i) {
            const pqxx::row& row = r[i];
            for (std::size_t j = 0; j < row.size(); ++j) {
                cout << row[j].c_str() << "\t";
            }
            cout << "\n";
        }
    } catch (const exception& e) {
        cerr << "SQL ERROR: " << e.what() << "\n";
    }
}

void runFileQuery(const QueryInfo& q) {
    try {
        string sql = readQueryFile(q.file);
        if (q.showSql) {
            cout << "Запрос:\n" << sql << "\n";
        }
        executeQuery(sql);
    } catch (const exception& e) {
        cerr << "ERROR: " << e.what() << "\n";
    }
}

void runSafeParamQuery() {
    try {
        string sql = readQueryFile("10_safe_param.sql");
        pqxx::connection conn(CONN_STR);
        pqxx::work tx(conn);
        string safeInput = "' OR '1'='1";
        pqxx::result r = tx.exec_params(sql, safeInput);
        tx.commit();
        cout << "Защищено. Найдено строк: " << r.size() << "\n";
    } catch (const exception& e) {
        cerr << "ERROR: " << e.what() << "\n";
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

        if (choice == 10) {
            cout << "\n--- 10. Защита: параметризованный запрос ---\n";
            runSafeParamQuery();
            continue;
        }

        auto it = QUERIES.find(choice);
        if (it == QUERIES.end()) {
            cout << "Неверный номер. Введите от 0 до 10.\n";
            continue;
        }

        cout << "\n--- " << choice << ". " << it->second.title << " ---\n";
        runFileQuery(it->second);
    }

    return 0;
}