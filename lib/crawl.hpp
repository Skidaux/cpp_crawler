#pragma once
#include <string>
#include "transmitter.hpp"
class crawlerInstance
{
public:
    std::string crawler_id;

    int crawl(const char *url, Transmitter &transmitter);
};
