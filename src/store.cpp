#include "../lib/store.hpp"
#include <fstream>
#include <iostream>
#include "../lib/helper.hpp"
#include <filesystem>

int Store::intializeDB(std::string id) {
    if (active) {
        std::filesystem::create_directories("websites/" + id);
        std::ofstream file("websites/" + id + "/logs" + ".db");
        
        if (!file.is_open()) {
            std::cerr << RED << STORE << "Couldnt open file" << std::endl;
            return 1;
        }
        file.close();
    } else {
        std::cout << GREEN << STORE << "Databased aint gonna load" << std::endl;
        return 0;
    }
    std::cout << GREEN << STORE << "Intialised Database" << std::endl;
    return 0;
};