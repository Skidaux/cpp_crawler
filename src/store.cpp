#include "../lib/store.hpp"
#include <fstream>
#include <iostream>
#include "../lib/helper.hpp"
#include <filesystem>
#include <sqlite3.h>

int Store::intializeDB(std::string id)
{
    std::string filepath = "websites/" + id + "/logs" + ".db";
    if (active)
    {
        std::filesystem::create_directories("websites/" + id);

        std::ofstream file(filepath);

        if (!file.is_open())
        {
            std::cerr << RED << STORE << "Couldnt open file" << std::endl;
            return 1;
        }
        file.close();
    }
    else
    {
        std::cout << GREEN << STORE << "Databased aint gonna load" << std::endl;
        return 0;
    }
    if (sqlite3_open(filepath.c_str(), &db) != SQLITE_OK)
    {
        std::cerr << RED << STORE << "Cannot open database: " << sqlite3_errmsg(db) << "\n";
        return 1;
    }
    const char *sql = "CREATE TABLE IF NOT EXISTS Sites(Url TEXT PRIMARY KEY, count INT NOT NULL);";
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK)
    {
        std::cerr << RED << STORE << "SQL Error: " << err_msg << "\n";
        sqlite3_free(err_msg);
    }
    else
    {
        std::cout << GREEN << STORE << "Table Created\n";
    }
    std::cout << GREEN << STORE << "Intialised Database" << std::endl;

    return 0;
};

bool Store::exists(std::string url)
{
    sqlite3_stmt *stmt = nullptr;
    const char *sql = "SELECT 1 FROM Sites WHERE Url = ? LIMIT 1;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << RED << STORE << "Prepare failed: " << sqlite3_errmsg(db) << "\n";
        return false;
    };

    sqlite3_bind_text(stmt, 1, url.c_str(), static_cast<int>(url.size()), SQLITE_STATIC);
    bool isMatch = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    return isMatch;
}

bool Store::insert(std::string url)
{
    sqlite3_stmt *stmt = nullptr;
    const char *sql =
        "INSERT INTO Sites(Url, count) VALUES(?, 1) "
        "ON CONFLICT(Url) DO UPDATE SET count = count + 1;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << RED << STORE << "Prepare failed: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    sqlite3_bind_text(stmt, 1, url.c_str(), static_cast<int>(url.size()), SQLITE_STATIC);
    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
    {

        std::cerr << RED << STORE << "Insert/Update failed: " << sqlite3_errmsg(db) << "\n";
        }
    sqlite3_finalize(stmt);
    return ok;
}

void Store::closeDB()
{
    sqlite3_close(db);
    std::cout << GREEN << STORE << "Closed Database\n";
}
