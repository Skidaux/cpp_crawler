#pragma once
#include <iostream>
#include <sqlite3.h>

class Store
{
public:
    int intializeDB(std::string id);
    void closeDB();
    bool active = false;
    std::string id;
    sqlite3 *db;
    bool insert(std::string url);
    bool exists(std::string url);
    char *err_msg = 0;
};
