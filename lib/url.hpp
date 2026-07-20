#pragma once
#include <string>
namespace Url
{
    struct URL
    {
        std::string protocol;
        std::string domain;
        std::string path;
        std::string query;
    };
    std::vector<std::string> extractLinks(const std::string &html);
    URL parseURL(const std::string &url);

}
