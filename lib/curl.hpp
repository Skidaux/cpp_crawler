#pragma once
#include <string>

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
    responseCurl fetch(const char *url);
    int initialize();
    int close();

}
