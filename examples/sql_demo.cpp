#include "udb/database.h"
#include "udb/sql/engine.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: udb_sql_demo <new-database-file>\n";
        return 1;
    }

    try {
        {
            auto database = udb::Database::Create(argv[1], 16);
            udb::sql::SqlEngine sql(database->GetCatalog());
            sql.ExecuteSQL("CREATE TABLE books (id INTEGER, title VARCHAR(80))");
            sql.ExecuteSQL("INSERT INTO books VALUES (1, 'Database Systems')");
            sql.ExecuteSQL("INSERT INTO books VALUES (2, 'Operating Systems')");
            database->Close();
        }

        auto database = udb::Database::Open(argv[1], 16);
        udb::sql::SqlEngine sql(database->GetCatalog());
        const auto result = sql.ExecuteSQL("SELECT id, title FROM books ORDER BY id");
        for (const auto& row : result.rows) {
            std::cout << row.GetValue(0).GetInteger() << " | " << row.GetValue(1).GetVarchar() << '\n';
        }
        database->Close();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
