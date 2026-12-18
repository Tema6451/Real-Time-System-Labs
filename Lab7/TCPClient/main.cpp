#include <iostream>
#include <string>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

bool send_line(SOCKET socket, const std::string& message)
{
    std::string data = message + "\n";
    int sent = 0;

    while (sent < static_cast<int>(data.size()))
    {
        int count = send(socket, data.c_str() + sent,
            static_cast<int>(data.size()) - sent, 0);

        if (count <= 0)
            return false;

        sent += count;
    }

    return true;
}

bool receive_line(SOCKET socket, std::string& message)
{
    message.clear();
    char symbol;

    while (true)
    {
        int count = recv(socket, &symbol, 1, 0);

        if (count <= 0)
            return false;

        if (symbol == '\n')
            return true;

        if (message.size() >= 1024)
            return false;

        message += symbol;
    }
}

int main()
{
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
    {
        std::cerr << "Can't start WinSock\n";
        return 1;
    }

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == INVALID_SOCKET)
    {
        std::cerr << "Can't create socket\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    if (connect(client, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) == SOCKET_ERROR)
    {
        std::cerr << "Connect error: " << WSAGetLastError() << std::endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to TCP server. Enter # to exit\n";

    std::string message;
    std::string answer;

    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, message))
            break;

        if (!send_line(client, message))
        {
            std::cerr << "Send error\n";
            break;
        }

        if (!receive_line(client, answer))
        {
            std::cerr << "Connection closed\n";
            break;
        }

        std::cout << "Server: " << answer << std::endl;

        if (message == "#")
            break;
    }

    closesocket(client);
    WSACleanup();
    return 0;
}
