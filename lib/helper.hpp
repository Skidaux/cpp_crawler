#pragma once
#include <string>
#include <iostream>
#include <string>
#include <random>

// Color definitions
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
// component definitions
#define CURL "[CURL] " RESET
#define CRAWL "[CRAWL] " RESET
#define NETWORK "[NETWORK] " RESET

namespace Helper
{
    std::string stripDomain(std::string url);
    int createWebDir(std::string domain);
    int writeHtml(std::string data, std::string path, std::string name);

    std::string rng_str(std::size_t length);
}
