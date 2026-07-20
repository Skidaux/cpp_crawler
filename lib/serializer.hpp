#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include "url.hpp"
#include "curl.hpp"
struct Data
{
    Curl::responseCurl Response;
    Url::URL Url;
    std::string id;
};
struct __attribute__((packed)) PacketHeader
{
    uint32_t total_payload_size;
};

enum class MessageType : uint8_t
{
    TEXT = 0,
    BINARY_DATA = 1
};

// struct ServerResponse
// {
//     MessageType type;
//     std::string text_data;
//     Data
// }

inline std::vector<uint8_t> serializeData(const Data &data)
{
    std::vector<uint8_t> buffer;

    uint32_t id_len = static_cast<uint32_t>(data.id.size());
    uint32_t domain_len = static_cast<uint32_t>(data.Url.domain.size());
    uint32_t path_len = static_cast<uint32_t>(data.Url.path.size());
    uint32_t type_len = static_cast<uint32_t>(data.Response.content_type.size());

    uint16_t http_status = static_cast<uint16_t>(data.Response.http_status);

    uint32_t payload_size = sizeof(http_status) + sizeof(data.Response.latency) + sizeof(id_len) + sizeof(domain_len) + sizeof(path_len) + sizeof(type_len) + id_len + domain_len + path_len + type_len;

    buffer.reserve(sizeof(PacketHeader) + payload_size);

    const uint8_t *header_ptr = reinterpret_cast<const uint8_t *>(&payload_size);
    buffer.insert(buffer.end(), header_ptr, header_ptr + sizeof(payload_size));

    const uint8_t *status_ptr = reinterpret_cast<const uint8_t *>(&http_status);
    buffer.insert(buffer.end(), status_ptr, status_ptr + sizeof(http_status));

    const uint8_t *latency_ptr = reinterpret_cast<const uint8_t *>(&data.Response.latency);
    buffer.insert(buffer.end(), latency_ptr, latency_ptr + sizeof(data.Response.latency));

    auto append_len = [&buffer](uint32_t len)
    {
        const uint8_t *p = reinterpret_cast<const uint8_t *>(&len);
        buffer.insert(buffer.end(), p, p + sizeof(len));
    };
    append_len(id_len);
    append_len(domain_len);
    append_len(path_len);
    append_len(type_len);

    buffer.insert(buffer.end(), data.id.begin(), data.id.end());
    buffer.insert(buffer.end(), data.Url.domain.begin(), data.Url.domain.end());
    buffer.insert(buffer.end(), data.Url.path.begin(), data.Url.path.end());
    buffer.insert(buffer.end(), data.Response.content_type.begin(), data.Response.content_type.end());

    return buffer;
};

// inline Data deserializeData(const uint8_t *buffer, size_t buffer_size)
// {
// }
int serialize(Data data);