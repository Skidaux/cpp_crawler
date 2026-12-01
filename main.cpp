
#include <iostream>
#include "lib/crawl.hpp"

#include "lib/transmitter.hpp"
#include <unistd.h>
#include "lib/helper.hpp"
#include "lib/metrics.hpp"
#include "lib/store.hpp"

int main(int argc, char *argv[])
{
    // structs and classes initialisation
    Store database;
    Transmitter transmitter;
    crawlerInstance Crawler(transmitter, database);

    // defaults
    Crawler.crawler_id = Helper::rng_str(6);
    Crawler.crawls = 0;
    Crawler.max_crawls = 2;
    Crawler.inboundOnly = true;
    Crawler.webInit = false;

    // transmitter.initializeConnection("127.0.0.1", 8080);
    Curl::initialize();

    if (Helper::argsParse(argc, argv, transmitter, Crawler, database))
    {
        Helper::readConf(transmitter, Crawler, database);
    };
    database.intializeDB(Crawler.crawler_id);
    // if a website has been provided in the flags or conf exec this
    if (!Crawler.webInit)
    {

        std::cout << MAGENTA << ENTRY << "Enter URL: ";
        std::getline(std::cin, Crawler.initial_site);

        Crawler.enqueue(Crawler.initial_site);
    }
    else
    {
        for (const std::string &url : Crawler.seed_urls)
        {
            Crawler.initial_site = url;
            Crawler.enqueue(url);
        }
    }

    transmitter.closeConnection();
    Curl::close();
    database.closeDB();
    return 0;
}
