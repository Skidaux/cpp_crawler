
#include <stdio.h>
#include <stdlib.h>
#include "../lib/curl.hpp"
#include <iostream>
#include <set>
#include <vector>
#include "../lib/helper.hpp"
#include "../lib/base64.hpp"
#include "../lib/serializer.hpp"
#include "../lib/crawl.hpp"
#include "../lib/transmitter.hpp"
#include "../lib/url.hpp"
#include "../lib/store.hpp"

crawlerInstance::crawlerInstance(
    Transmitter &transmitter, Store &database)
    : transmitter(transmitter), database(database)
{
}

int crawlerInstance::crawl(const char *url)
{
    Url::URL site = Url::parseURL(url);

    // std::string domain = stripDomain(argv[i]);
    // Helper::createWebDir(site.domain);
    Curl::responseCurl data = Curl::fetch(url);
    std::cout << GREEN << CRAWL << "id: " << crawler_id << " status: " << data.http_status << " content type: " << data.content_type << " time: " << data.latency << " domain: " << site.domain << site.path << std::endl;
    std::string filename = base64::encode(site.path) + ".html";
    std::string path = crawler_id + "/" + site.domain;
    Helper::writeHtml(data.content, path, filename);

    Data tosend = {
        data,
        site,
        crawler_id};
    // serialize(tosend);
    transmitter.sendData(tosend);
    // std::cout << data.e_url;`
    std::vector<std::string> links = Url::extractLinks(data.content);
    std::set<std::string> de_duped(links.begin(), links.end());
    std::vector<std::string> de_links(de_duped.begin(), de_duped.end());
    for (int i = 0; i < de_links.size(); i++)
    {
        std::cout << GREEN << CRAWL << YELLOW << i << RESET << " " << de_links[i] << "\n";
        if (de_links[i][0] == '/')
        {
            enqueue((site.protocol + site.domain + de_links[i]));
        }
        else
        {
            enqueue(de_links[i]);
        }
    }
    crawls++;
    if (crawls < max_crawls)
    {
        sleep(2);
        std::string new_url = site.protocol + "://" + site.domain + de_links[crawls];
        std::cout << GREEN << CRAWL << "Crawling: " << new_url << "\n";
    }
    dequeue();
    return 0;
}

void crawlerInstance::enqueue(std::string url)
{
    Queue.push_back(url);
    std::cout << GREEN << CRAWL << "Crawling: " << url << "\n";
    crawl(Queue.front().c_str());
}

void crawlerInstance::dequeue()
{
    Queue.pop_back();
}