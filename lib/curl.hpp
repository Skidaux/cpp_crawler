#pragma once
#include <string>

namespace Curl
{
    struct responseCurl
    {
        std::string content;
        std::string content_type;
        long http_status;
        double latency;
    };
    responseCurl fetch(const char *url);

}
