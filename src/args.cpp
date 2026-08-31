

#include <iostream>
#include "../lib/crawl.hpp"
#include <vector>
#include "../lib/transmitter.hpp"
#include <unistd.h>
#include "../lib/helper.hpp"
#include "../lib/metrics.hpp"
#include <cstring>
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>
#include "../lib/store.hpp"
// struct Conf {

// };

int Helper::argsParse(int argc, char *argv[], Transmitter &transmitter, crawlerInstance &Crawler, Store &database) {
        // int flags = 0;
        // int inputs = 0;
        if (argc == 1) return 1;
        std::cout << MAGENTA << ENTRY << YELLOW << argc << RESET << " aguments" << "\n";
        for (int i = 0; i < argc; i++) {
            if (std::strcmp(argv[i], "-net") == 0) {

                if (transmitter.initializeConnection("127.0.0.1", 8080) == 0) {
                    transmitter.startListening();
                    // std::cout << GREEN << "In\n";
                } 
            }
            if (std::strcmp(argv[i], "-db") == 0) {
                database.active = true;
            }
            if (std::strcmp(argv[i], "-out") == 0) {
                Crawler.inboundOnly = false;
            }
            if (std::strcmp(argv[i], "-c") == 0) {
                i++;
                Crawler.crawls = std::stoi(argv[i]);
            }
            if (std::strcmp(argv[i], "-max") == 0 && i + 1 < argc) {
                i++;
                Crawler.max_crawls = std::stoi(argv[i]);
            }
            if (std::strcmp(argv[i], "-id") == 0 && i + 1 < argc) {
                i++;
                Crawler.crawler_id = argv[i];
            }
            if (std::strcmp(argv[i], "-w") == 0) {
                // for (int j = std::stoi(argv[i]); i <= argc; i++) {
                //     std::cout << j << argv[j] << argc;
                //     // Crawler.crawl(argv[j], transmitter);
                // }
                Crawler.webInit = true;
                i++;
                while (i < argc) {
                    
                    
                    // std::cout << "count " << i << " Argument " << argv[i] << " amount " << argc << "\n";
                    Crawler.crawl(argv[i], transmitter, database);
                    i++;
                }
            }
        }
        return 0;
        
    }

int Helper::readConf(Transmitter &transmitter, crawlerInstance &Crawler, Store &database) {
    try {
        std::ifstream file("conf.json");
        nlohmann::json data = nlohmann::json::parse(file);

        Crawler.crawler_id = data["id"].get<std::string>();
        Crawler.crawls = data["crawls"].get<int>();
        Crawler.max_crawls = data["maxCrawls"].get<int>();
        if (data["network"].get<bool>()) transmitter.initializeConnection("127.0.0.1", 8080);
        if (data["outbound"].get<bool>()) Crawler.inboundOnly = false;
        if (data["database"].get<bool>()) database.active = true;
        // std::cout << data["network"].get<bool>(), "\n";

    }
    catch (int err) {
        return 1;
    }
    return 0;
}
    
