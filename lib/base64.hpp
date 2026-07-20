// base64.hpp
#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

namespace base64
{

    static constexpr char chars[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789-_";

    inline std::string encode(const std::vector<unsigned char> &data)
    {
        std::string out;
        int val = 0;
        int bits = -6;

        for (unsigned char c : data)
        {
            val = (val << 8) | c;
            bits += 8;

            while (bits >= 0)
            {
                out.push_back(chars[(val >> bits) & 0x3F]);
                bits -= 6;
            }
        }

        if (bits > -6)
        {
            out.push_back(chars[((val << 8) >> (bits + 8)) & 0x3F]);
        }

        // URL-safe Base64 omits '=' padding.
        return out;
    }

    inline std::string encode(const std::string &text)
    {
        return encode(std::vector<unsigned char>(text.begin(), text.end()));
    }

    inline std::vector<unsigned char> decode(const std::string &input)
    {
        std::vector<int> table(256, -1);

        for (int i = 0; i < 64; ++i)
        {
            table[static_cast<unsigned char>(chars[i])] = i;
        }

        std::vector<unsigned char> out;
        int val = 0;
        int bits = -8;

        for (unsigned char c : input)
        {
            if (std::isspace(c))
                continue;

            if (c == '=')
                break; // Accept padded input as well.

            int decoded = table[c];
            if (decoded == -1)
                throw std::invalid_argument("Invalid Base64URL character");

            val = (val << 6) | decoded;
            bits += 6;

            if (bits >= 0)
            {
                out.push_back(static_cast<unsigned char>((val >> bits) & 0xFF));
                bits -= 8;
            }
        }

        return out;
    }

    inline std::string decode_to_string(const std::string &input)
    {
        auto bytes = decode(input);
        return std::string(bytes.begin(), bytes.end());
    }

} // namespace base64