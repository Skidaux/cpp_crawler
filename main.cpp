
#include <iostream>
#include "lib/crawl.hpp"
#include "lib/helper.hpp"
#include "lib/transmitter.hpp"
#include <unistd.h>
int main(int argc, char *argv[])
{
    Transmitter transmitter;

    transmitter.initializeConnection("127.0.0.1", 8080);
    transmitter.startListening();
    // std::cout << transmitter.isRunning;

    if (!argc < 2)
    {
        for (int i = 1; i < argc; i++)
        {
            crawlerInstance Crawler;
            Crawler.crawler_id = Helper::rng_str(6);
            std::cout << CYAN << "Crawler ID: " << RED << Crawler.crawler_id << RESET << "\n"
                      << std::endl;
            std::cout << "Argument [" << YELLOW << i << RESET "]: " << argv[i] << "\n";
            Crawler.crawl(argv[i], transmitter);
        }
    }
    if (argc == 1)

    {

        crawlerInstance Crawler;
        Crawler.crawler_id = Helper::rng_str(6);
        std::cout << "Crawler ID: " << YELLOW << Crawler.crawler_id << RESET << "\n"
                  << std::endl;
        std::string url;
        std::cout << "Enter url here: ";
        std::cin >> url;
        Crawler.crawl(url.c_str(), transmitter);
    }
    // sleep(10);
    transmitter.closeConnection();
    return 0;
}