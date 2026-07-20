#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <string>

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((std::string *)userp)->append((char *)contents, size * nmemb);
    return size * nmemb;
}
namespace Curl
{
    struct Setup
    {
    };
    struct responseCurl
    {
        std::string content;
        std::string content_type;
        long http_status;
        double latency;
    };

    responseCurl fetch(const char *url)
    {
        CURL *curl = curl_easy_init();
        if (!curl)
        {
            fprintf(stderr, "init failed\n");
        }

        responseCurl data;

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data.content);

        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK)
        {
            fprintf(stderr, "Download problem: %s\n", curl_easy_strerror(result));
        }

        char *raw_type;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &data.http_status);
        curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &raw_type);
        curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &data.latency);
        data.content_type = raw_type;

        curl_easy_cleanup(curl);

        return data;
    }
}