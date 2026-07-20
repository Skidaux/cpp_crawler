
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "../lib/serializer.hpp"
#include "../lib/helper.hpp"
#include "../lib/transmitter.hpp"

// Deprecated
int serialize(Data data)
{

    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0)
    {
        std::cerr << NETWORK << "Error unable to create socket \n";
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0)
    {
        std::cerr << "Invalid IP address \n";
        close(sock_fd);
        return 1;
    }

    std::cout << "Connecting to server \n";
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        std::cerr << "Error: Connection failed.\n";
        close(sock_fd);
        return 1;
    }
    std::cout << "Connected efficiently via TCP!\n";
    std::vector<uint8_t> tx_packet = serializeData(data);
    ssize_t bytes_sent = send(sock_fd, tx_packet.data(), tx_packet.size(), 0);

    if (bytes_sent < 0)
    {
        std::cerr << "Error: Failed to transmit payload data.\n";
    }
    else
    {
        std::cout << "Successfully sent " << bytes_sent << " raw bytes over TCP.\n";
    }

    close(sock_fd);
    return 0;
}