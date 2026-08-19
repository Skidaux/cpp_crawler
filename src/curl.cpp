#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <string>
#include "../lib/helper.hpp"
size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((std::string *)userp)->append((char *)contents, size * nmemb);
    return size * nmemb;
}
namespace Curl
{

    struct responseCurl
    {
        std::string content;
        std::string content_type;
        std::string e_url;
        long http_status;
        double latency;
    };
    CURL *curl = nullptr;

    int initialize()
    {

        curl = curl_easy_init();
        if (!curl)
        {
            std::cerr << RED << FETCH << "Failed to initialize CURL\n";
            return 1;
        }
        std::cout << GREEN << FETCH << "Initialized CURL\n";
        return 0;
    }
    int close()
    {
        curl_easy_cleanup(curl);
        std::cout << GREEN << FETCH << "Cleaned CURL\n";
        return 0;
    }
    responseCurl fetch(const char *url)
    {
        // CURL *curl = curl_easy_init();
        // if (!curl)
        // {
        //     fprintf(stderr, "init failed\n");
        // }

        responseCurl data;

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data.content);

        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK)
        {
            std::cerr << RED << FETCH << "Download problem: " << curl_easy_strerror(result) << std::endl;
        }

        char *raw_type;

        // curl_easy_getinfo(curl, CURLINFO_CAPATH, &data.e_url);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &data.http_status);
        curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &raw_type);
        curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &data.latency);
        data.content_type = raw_type;
        // std::cout << &data.url << "\n"
        //           << std::endl;
        return data;
    }
}