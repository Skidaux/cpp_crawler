#pragma once
#include <string>
#include "transmitter.hpp"
#include <vector>

class crawlerInstance
{
private:
    Transmitter &transmitter;
    Store &database;

public:
    std::string crawler_id;
    std::string initial_site;
    long int max_crawls;
    long int crawls;
    bool inboundOnly;
    bool webInit;
    std::vector<std::string> Queue;
    std::vector<std::string> seed_urls;

    crawlerInstance(Transmitter &transmitter, Store &database);

    int crawl(const char *url);
    void enqueue(std::string url);
    void dequeue();
};
