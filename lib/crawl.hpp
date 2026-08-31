#pragma once
#include <string>
#include "transmitter.hpp"
class crawlerInstance
{
public:
    std::string crawler_id;
    long int max_crawls;
    long int crawls;
    bool inboundOnly;
    bool webInit;
    int crawl(const char *url, Transmitter &transmitter, Store &database);
};
