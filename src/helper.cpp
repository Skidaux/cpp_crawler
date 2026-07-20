#include <string>
#include <regex>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>

namespace Helper
{
    std::string stripDomain(std::string url)
    {
        std::regex url_cleaner(R"(^https?://|/.*$)");
        std::string clean_domain = std::regex_replace(url, url_cleaner, "");
        return clean_domain;
    }

    // std::string extractPath(std::string url)
    // {
    //     std::regex extract(R"(https?://[^/]+(/.*))");
    //     std::string path = std::regex_replace()
    //     return path;
    // }

    int createWebDir(std::string domain)
    {
        if (!std::filesystem::exists("websites"))
            std::filesystem::create_directory("websites");
        std::filesystem::create_directory("websites/" + domain);
        return 0;
    }

    int writeHtml(std::string data, std::string path, std::string name)
    {
        // std::cout << path << name << std::endl;
        std::filesystem::path filepath = std::filesystem::current_path() / "websites" / path / name;

        std::filesystem::create_directories(filepath.parent_path());

        std::ofstream file(filepath);
        file << data;
        file.close();
        return 0;
    }

    std::string rng_str(std::size_t length)
    {
        // Define the character pool
        const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

        // Initialize the random number engine with a hardware-based random device seed
        std::random_device rd;
        std::mt19937 generator(rd());

        // Create a uniform distribution to map to index positions in the character pool
        std::uniform_int_distribution<std::size_t> distribution(0, characters.size() - 1);

        std::string random_string;
        random_string.reserve(length); // Optimization to prevent reallocations

        for (std::size_t i = 0; i < length; ++i)
        {
            random_string += characters[distribution(generator)];
        }

        return random_string;
    }
}