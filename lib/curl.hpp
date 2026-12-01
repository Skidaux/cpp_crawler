#pragma once
#include <string>

namespace Curl
{
    struct responseCurl
    {
        std::string content;
        std::string content_type;
        std::string e_url;
        long http_status = 0;
        double latency = 0.0;
        bool success = false;
    };
    responseCurl fetch(const char *url);
    int initialize();
    int close();

}
