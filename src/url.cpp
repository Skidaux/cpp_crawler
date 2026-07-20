#include <iostream>
#include <regex>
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
    std::vector<std::string> extractLinks(const std::string &html)
    {
        std::vector<std::string> results;

        // Handles: href="...", href='...', href=... (no quotes)
        // Also handles extra whitespace and newlines
        std::regex pattern(
            R"(<a\s+[^>]*href\s*=\s*(?:[\"']([^\"']*)[\"']|([^\s>]+))[^>]*>)",
            std::regex::icase);

        std::smatch match;
        std::string::const_iterator searchStart(html.cbegin());

        while (std::regex_search(searchStart, html.cend(), match, pattern))
        {
            // match[1] = quoted URL, match[2] = unquoted URL
            std::string url = match[1].matched ? match[1].str() : match[2].str();
            results.push_back(url);
            searchStart = match.suffix().first;
        }

        return results;
    }
    bool validateUrl(std::string link)

    {
        bool great;
        great = true;
        return great;
    }
    URL parseURL(const std::string &url)
    {
        URL parts;
        std::regex pattern(
            R"(<a\s+[^>]*href\s*=\s*(?:[\"']([^\"']*)[\"']|([^\s>]+))[^>]*>)",
            std::regex::icase);

        std::smatch match;
        if (std::regex_search(url, match, pattern))
        {
            parts.protocol = match[1].str();
            parts.domain = match[2].str();
            parts.path = match[3].str().empty() ? "/" : match[3].str();
            parts.query = match[4].str();
        }

        return parts;
    }

}
