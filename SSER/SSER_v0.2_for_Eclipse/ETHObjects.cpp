// ETH_TCP_CLIENT.cpp
#include "ETHObjects.h"
#include <iostream>
#include <thread>

#ifndef _WIN32
#include <sys/ioctl.h> // ioctl (Linux 전용)
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * 소켓 상태 및 연결 관리
 *
 * 1. `is_open()` 함수:
 *    - 소켓의 물리적 상태(파일 디스크립터 유효성)를 확인합니다.
 *    - 클라이언트가 연결을 끊어도 소켓이 닫히지 않으면 `is_open()`은 여전히 `true`를 반환할 수 있습니다.
 *    - 따라서 `is_open()`은 송수신 작업 실패를 기준으로 상태를 보장해야 합니다.
 *
 * 2. 클라이언트 연결 종료 감지:
 *    - 클라이언트가 연결을 끊으면 송수신 작업 중 `boost::asio::error::eof` 또는 
 *      `boost::asio::error::connection_reset` 오류가 반환됩니다.
 *    - 이 오류를 기반으로 소켓을 닫고 상태를 업데이트해야 합니다.
 *
 * 3. 송수신 실패 후 처리:
 *    - 송수신 작업 중 오류 발생 시:
 *      - 소켓을 닫습니다(`client_socket->close()`).
 *      - 연결 상태를 초기화합니다(`client_connected.store(false)`).
 *
 * 4. 상태 보장:
 *    - 소켓을 닫은 후에는 `is_open()`이 `false`를 반환하여 상태를 정확히 반영합니다.
 *    - 하지만, 네트워크 연결 상태는 항상 송수신 작업의 결과로 확인해야 합니다.
 *
 * 5. 권장 처리 흐름:
 *    - 송수신 작업 중 오류를 확인(`boost::system::error_code`).
 *    - 오류 발생 시 소켓을 닫고 상태 초기화.
 *
 * 결론:
 * - `is_open()`은 소켓의 물리적 상태만 확인하므로 네트워크 연결 상태를 보장하지 못합니다.
 * - 네트워크 연결 상태는 항상 송수신 작업의 결과(`boost::asio::error_code`)로 확인해야 합니다.
 * - 송수신 작업 실패 시 소켓을 닫고 상태를 명확히 초기화하여 안전하게 새로운 연결 요청을 처리할 수 있도록 합니다.
 * 
 * 물리적 연결 해제
 * - 케이블이 빠지는 등 물리적인 연결 해제 상태는 확인이 안된다.
 * - ping, 핸드쉐이킹 등 감시 모듈이 필요, 감지되면 소켓 리셋
 * - 없다면, 프로그램 재 기동 또는 수동 연결 종료 후 재 연결
 */


/////////////////////////////////////////////////////////////////////////////////////////////
// Member functions of ETH_TCP_CLIENT class  

ETH_TCP_CLIENT::ETH_TCP_CLIENT()
    : io_context(), socket(io_context), server_ip(""), server_port(0), connected(false) {}

ETH_TCP_CLIENT::~ETH_TCP_CLIENT()
{
    closeConnection();
}

void ETH_TCP_CLIENT::setServerDetails(const std::string &ip, uint16_t port)
{
    server_ip = ip;
    server_port = port;
}

bool ETH_TCP_CLIENT::connectToServer()
{
    if (server_ip.empty() || server_port == 0)
    {
        std::cerr << "Server IP and port must be set before connecting." << std::endl;
        return false;
    }

    try
    {
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(server_ip, std::to_string(server_port));
        boost::asio::connect(socket, endpoints);

        connected = true;
        std::cout << "Connected to server " << server_ip << ":" << server_port << std::endl;
        return true;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Connection failed: " << e.what() << std::endl;
        connected = false;
        return false;
    }
}

bool ETH_TCP_CLIENT::isConnected() const
{
    return connected;
}

size_t ETH_TCP_CLIENT::getAvailableDataSize()
{
    try
    {
        return socket.available();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error checking available data: " << e.what() << std::endl;
        return 0;
    }
}

bool ETH_TCP_CLIENT::receiveFixedSizeData(void *buffer, size_t size)
{
    if (connected)
    {
        try
        {
            boost::asio::read(socket, boost::asio::buffer(buffer, size));
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Receive failed: " << e.what() << std::endl;
            connected = false;
            return false;
        }
    }
    return false;
}

bool ETH_TCP_CLIENT::sendFixedSizeData(const void *buffer, size_t size)
{
    if (!connected)
    {
        try
        {
            boost::asio::write(socket, boost::asio::buffer(buffer, size));
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Send failed: " << e.what() << std::endl;
            connected = false;
            return false;
        }
    }
    return false;
}

void ETH_TCP_CLIENT::closeConnection()
{
    if (socket.is_open())
    {
        socket.close();
        connected = false;
        std::cout << "Connection closed." << std::endl;
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////
// Member functions of ETH_TCP_SERVER class

ETH_TCP_SERVER::ETH_TCP_SERVER(uint16_t port)
    : acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)),
        client_connected(false), // 여기서 초기화
        running(false)           // 여기서 초기화
{
}

ETH_TCP_SERVER::~ETH_TCP_SERVER()
{
    stop();
}

void ETH_TCP_SERVER::start()
{
    if (running.load())
    {
        std::cerr << "Server is already running." << std::endl;
        return;
    }

    running.store(true);

    // Accept 전용 스레드 시작
    std::cout << "Server started. Waiting for client connections..." << std::endl;
    accept_thread = std::thread(&ETH_TCP_SERVER::acceptLoop, this);
    accept_thread.detach();
}

void ETH_TCP_SERVER::stop()
{
    running.store(false);

    if (client_socket && client_socket->is_open())
    {
        client_socket->close();
    }

    acceptor.close();
    io_context.stop();

    if (accept_thread.joinable())
    {
        accept_thread.join();
    }

    std::cout << "Server stopped." << std::endl;
}

void ETH_TCP_SERVER::acceptLoop()
{
    while (running.load())
    {
        try
        {
            auto new_socket = std::make_shared<boost::asio::ip::tcp::socket>(io_context);
            boost::system::error_code error;

            // 새로운 클라이언트 연결 대기
            acceptor.accept(*new_socket, error);
            if (!error && new_socket->is_open())
             {
                if (client_connected.load())
                {
                    // 기존 연결이 활성화된 경우
                    std::cerr << "New client attempted to connect, but a client is already connected." << std::endl;
                    new_socket->close();
                }
                else
                {
                    // 새로운 클라이언트 연결 수락
                    client_socket = new_socket;
                    client_connected.store(true);
                    std::cout << "Client connected: " << client_socket->remote_endpoint() << std::endl;
                }
            }
            else
            {
                std::cerr << "Failed to accept client: " << error.message() << std::endl;
            }    
        }
        catch (const std::exception &e)
        {
            std::cerr << "Exception in acceptLoop: " << e.what() << std::endl;
        }
    }

}
void ETH_TCP_SERVER::resetClientSocket()
{
    if (client_socket && client_socket->is_open())
    {
        client_socket->close(); // 소켓 닫기
    }
    client_socket = std::make_shared<boost::asio::ip::tcp::socket>(io_context);
    client_connected.store(false); // 상태 초기화
}

bool ETH_TCP_SERVER::sendFixedSizeData(const void *buffer, size_t size)
{
    if (!client_connected.load() || !client_socket->is_open())
    {
        client_connected.store(false);
        return false;
    }

#ifndef _WIN32
    // Linux 환경에서 송신 버퍼 상태 확인
    int bytes_in_send_buffer = 0;
    int max_buffer_size = 0;

    int fd = client_socket->native_handle(); // Boost.Asio 소켓의 파일 디스크립터 가져오기

    if (ioctl(fd, TIOCOUTQ, &bytes_in_send_buffer) < 0) // TIOCOUTQ: 송신 대기열 사용량 확인
    {
        std::cerr << "Failed to check send buffer usage on Linux." << std::endl;
        return false;
    }

    // 최대 버퍼 크기 확인
    socklen_t opt_size = sizeof(max_buffer_size);
    if (getsockopt(fd, SOL_SOCKET, SO_SNDBUF, &max_buffer_size, &opt_size) < 0)
    {
        std::cerr << "Failed to get send buffer size on Linux." << std::endl;
        return false;
    }

    // 남은 공간 계산
    int available_space = max_buffer_size - bytes_in_send_buffer;

    tx_buffer_available = available_space;

    // 가용 공간 확인
    if (available_space < static_cast<int>(20000))
    {
        // std::cerr << "Not enough space in send buffer. Available: " << available_space
        //           << " bytes, Required: " << size << " bytes." << std::endl;
        return false;
    }
#endif

    boost::system::error_code error;
    size_t bytes_written = boost::asio::write(*client_socket, boost::asio::buffer(buffer, size), error);
    if (error)
    {
        std::cerr << "Send failed: " << error.message() << std::endl;
        resetClientSocket(); // 연결 초기화
        return false;
    }

    return bytes_written == size;
}

bool ETH_TCP_SERVER::receiveFixedSizeData(void *buffer, size_t size)
{
    if (!client_connected.load() || !client_socket->is_open())
    {
        client_connected.store(false);
        return false;
    }

    boost::system::error_code error;
    size_t bytes_read = boost::asio::read(*client_socket, boost::asio::buffer(buffer, size), error);

    if (error)
    {
        std::cerr << "Receive failed: " << error.message() << std::endl;
        resetClientSocket(); // 연결 초기화
        return false;
    }

    return bytes_read == size;
}

bool ETH_TCP_SERVER::isClientConnected() const
{
    return client_connected.load();
}

size_t ETH_TCP_SERVER::getAvailableDataSize() const
{
    if (!client_connected.load() || !client_socket->is_open())
    {
        return 0;
    }

    boost::system::error_code error;
    return client_socket->available(error);
}
