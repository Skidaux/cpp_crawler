#pragma once
#include <string.h>
#include "serializer.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include "helper.hpp"
#include <thread>
#include <errno.h>
#include <sys/time.h>
struct Transmitter
{
    // const char *address;
    // int port;
    bool isRunning = false;

    int sock_fd;

    sockaddr_in server_addr{};
    std::thread listener_thread;
    int initializeConnection(const char *address, int port)
    {
        sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        isRunning = true;

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);

        if (inet_pton(AF_INET, address, &server_addr.sin_addr) <= 0)
        {
            std::cerr << RED << NETWORK << "Invalid IP address \n";
            isRunning = false;
            close(sock_fd);
            return 1;
        }

        std::cout << GREEN << NETWORK << "Connecting to server \n";
        if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        {
            std::cerr << RED << NETWORK << "Error: Connection failed.\n";
            isRunning = false;
            close(sock_fd);
            return 1;
        }
        std::cout << GREEN << NETWORK << "Connected efficiently via TCP!\n";
        return 0;
    }

    int sendData(Data data)
    {
        if (isRunning) {
        std::vector<uint8_t> tx_packet = serializeData(data);
        ssize_t bytes_sent = send(sock_fd, tx_packet.data(), tx_packet.size(), 0);

        if (bytes_sent < 0)
        {
            std::cerr << RED << NETWORK << "Error: Failed to transmit payload data.\n";
        }
        else
        {
            std::cout << GREEN << NETWORK << "Successfully sent " << bytes_sent << " raw bytes over TCP.\n";
        }
        }
        return 0;
    }
    int startListening()
    {
        struct timeval tv;
        tv.tv_sec = 1;
        tv.tv_usec = 0;
        setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

        listener_thread = std::thread([this]()
                                      {
                                 uint8_t buffer[4096];
                                 std::string text_buffer;
                                 while (isRunning)
                                 {
                                     ssize_t bytes_received = recv(sock_fd, buffer, sizeof(buffer), 0);
                                     if (bytes_received > 0)
                                     {
                                         std::cout << GREEN << NETWORK << "Received " << bytes_received << " bytes from server \n";
                                         text_buffer.append(reinterpret_cast<const char *>(buffer), bytes_received);
                                         size_t pos;
                                         while ((pos = text_buffer.find('\n')) != std::string::npos) {
                                            std::string message = text_buffer.substr(0, pos);
                                            text_buffer.erase(0, pos + 1);
                                            std::cout << GREEN << NETWORK << "Server message: " << message << "\n";
                                         }
                                     }
                                     else if (bytes_received == 0)
                                     {
                                         std::cout << RED << NETWORK << "Server closed connection\n";
                                         isRunning = false;
                                     }
                                     else
                                     {
                                        if (errno != EAGAIN && errno != EWOULDBLOCK) {
                                         std::cerr << RED << NETWORK << "Receive error\n";
                                         isRunning = false;
                                         }
                                     }
                                 } });

        return 0;
    }
    int closeConnection()
    {
        if (isRunning == true) {
        isRunning = false;
        close(sock_fd);
        if (listener_thread.joinable())
        {
            listener_thread.join();
        }
        std::cout << GREEN << NETWORK << "Connection closed" << std::endl;
        }

        return 0;
    }
};
