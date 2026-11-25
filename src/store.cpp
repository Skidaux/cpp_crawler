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
    const char *sql = "CREATE TABLE IF NOT EXISTS Sites(Url TEXT, count INT);";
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

void Store::closeDB()
{
    sqlite3_close(db);
    std::cout << GREEN << STORE << "Closed Database\n";
}