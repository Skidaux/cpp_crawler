
#include <iostream>
#include "lib/crawl.hpp"

#include "lib/transmitter.hpp"
#include <unistd.h>
#include "lib/helper.hpp"
#include "lib/metrics.hpp"

int main(int argc, char *argv[])
{
    Transmitter transmitter;
    crawlerInstance Crawler;
    
    //defaults
    Crawler.crawler_id = Helper::rng_str(6);
    Crawler.crawls = 0;
    Crawler.max_crawls = 2;
    Crawler.inboundOnly = true;
    Crawler.webInit = false;


    // transmitter.initializeConnection("127.0.0.1", 8080);
    Curl::initialize();

    if(Helper::argsParse(argc, argv, transmitter, Crawler)) {
        Helper::readConf(transmitter, Crawler);
    };

    // if a website has been provided in the flags or conf exec this
    if (!Crawler.webInit) {
        std::string url;
        std::cout << MAGENTA << ENTRY << "Enter URL: ";
        std::getline(std::cin, url);

        Crawler.crawl(url.c_str(), transmitter);

        
    }


    transmitter.closeConnection();
    Curl::close();
    return 0;
}