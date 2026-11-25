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
    char *err_msg = 0;
};
