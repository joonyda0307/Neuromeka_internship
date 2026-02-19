#ifndef ETH_OBJECTS_H
#define ETH_OBJECTS_H
#pragma once

// #include <boost/asio.hpp>
#include <string>
#include <memory>
#include <iostream>
#include <thread>
#include <atomic>


class ETH_TCP_CLIENT
{
public:
    ETH_TCP_CLIENT();
    ~ETH_TCP_CLIENT();

    void setServerDetails(const std::string &ip, uint16_t port);
    bool connectToServer();
    bool isConnected() const;
    size_t getAvailableDataSize();
    bool receiveFixedSizeData(void *buffer, size_t size);
    bool sendFixedSizeData(const void *buffer, size_t size);
    void closeConnection();

private:
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::socket socket;
    std::string server_ip;
    uint16_t server_port;
    bool connected;
};

// This class manages a single TCP client connection.

class ETH_TCP_SERVER
{
public:
    ETH_TCP_SERVER(uint16_t port);
    ~ETH_TCP_SERVER();

    void start();
    void stop();
    void resetClientSocket();

    bool sendFixedSizeData(const void *buffer, size_t size);
    bool receiveFixedSizeData(void *buffer, size_t size);

    bool isClientConnected() const;
    size_t getAvailableDataSize() const;

    int tx_buffer_available = 0;

private:
    void acceptLoop();           // Accept 전용 스레드에서 실행되는 함수
 
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::acceptor acceptor;
    std::shared_ptr<boost::asio::ip::tcp::socket> client_socket;

    std::atomic<bool> client_connected;
    std::atomic<bool> running;

    std::thread accept_thread;   // Accept 전용 스레드
};


#endif // ETH_OBJECTS_H