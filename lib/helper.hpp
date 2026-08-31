#pragma once
#include <string>
#include <iostream>
#include <string>
#include <random>
#include "store.hpp"

class crawlerInstance;
struct Transmitter;

// Color definitions
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define MAGENTA "\033[35m"
// component definitions
#define FETCH "[CURL]    " RESET
#define CRAWL "[CRAWL]   " RESET
#define NETWORK "[NETWORK] " RESET
#define ENTRY "[ENTRY]   " RESET
#define STORE "[DB]      " RESET

namespace Helper
{
    std::string stripDomain(std::string url);
    int createWebDir(std::string domain);
    int writeHtml(std::string data, std::string path, std::string name);

    std::string rng_str(std::size_t length);
    int readConf(Transmitter &transmitter, crawlerInstance &Crawler, Store &database);
    int argsParse(int argc, char *argv[], Transmitter &transmitter, crawlerInstance &Crawler, Store &db);
}
