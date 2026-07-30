
#include <iostream>
#include "lib/crawl.hpp"

#include "lib/transmitter.hpp"
#include <unistd.h>
#include "lib/helper.hpp"
#include "lib/metrics.hpp"

int main(int argc, char *argv[])
{
    Transmitter transmitter;

    transmitter.initializeConnection("127.0.0.1", 8080);
    Curl::initialize();
    // std::cout << transmitter.isRunning;

    if (!argc < 2)
    {

        for (int i = 1; i < argc; i++)
        {
            transmitter.startListening();
            crawlerInstance Crawler;
            Crawler.max_crawls = 2;
            Crawler.crawls = 0;
            Crawler.inboundOnly = true;
            Crawler.crawler_id = Helper::rng_str(6);
            std::cout << CYAN << "Crawler ID: " << BLUE << Crawler.crawler_id << RESET << "\n";
            std::cout << CYAN << "Max crawls: " << YELLOW << Crawler.max_crawls << RESET << "\n";
            std::cout << "Argument [" << YELLOW << i << RESET "]: " << argv[i] << "\n";
            Crawler.crawl(argv[i], transmitter);
        }
    }
    if (argc == 1)

    {

        crawlerInstance Crawler;
        // Crawler.crawler_id = Helper::rng_str(6);
        // std::cout << "Crawler ID: " << YELLOW << Crawler.crawler_id << RESET << "\n"
        //           << std::endl;
        Crawler.crawls = 0;
        Crawler.inboundOnly = true;
        // URL user input
        std::string url;
        std::cout << MAGENTA << ENTRY << "Enter URL: ";
        std::getline(std::cin, url);

        // Crawler ID input
        std::cout << MAGENTA << ENTRY << "Enter Crawler ID: ";
        std::getline(std::cin, Crawler.crawler_id);

        std::cout << MAGENTA << ENTRY << "Enter Max Crawls: ";
        std::cin >> Crawler.max_crawls;

        transmitter.startListening();
        Crawler.crawl(url.c_str(), transmitter);
        double mem_used = std::round(static_cast<double>(Metrics::readMemory()) / (1024.0 * 1024.0) * 100.0) / 100.0;

        std::cout << BLUE << ENTRY << "memory used: " << mem_used << std::endl;
    }
    // sleep(10);

    transmitter.closeConnection();
    Curl::close();
    return 0;
}