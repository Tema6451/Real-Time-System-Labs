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

    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == INVALID_SOCKET)
    {
        std::cerr << "Can't create socket\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) == SOCKET_ERROR)
    {
        std::cerr << "Bind error: " << WSAGetLastError() << std::endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    if (listen(listening, SOMAXCONN) == SOCKET_ERROR)
    {
        std::cerr << "Listen error: " << WSAGetLastError() << std::endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    std::cout << "TCP server waiting on port 54000\n";

    SOCKET client = accept(listening, nullptr, nullptr);
    closesocket(listening);

    if (client == INVALID_SOCKET)
    {
        std::cerr << "Accept error: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    std::cout << "Client connected\n";

    std::string message;

    while (receive_line(client, message))
    {
        std::cout << "Client: " << message << std::endl;

        if (message == "#")
        {
            send_line(client, "BYE");
            std::cout << "TCP server stopped\n";
            break;
        }

        if (!send_line(client, "Echo: " + message))
        {
            std::cerr << "Send error\n";
            break;
        }
    }

    closesocket(client);
    WSACleanup();
    return 0;
}
