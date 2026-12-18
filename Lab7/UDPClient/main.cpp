#include <iostream>
#include <string>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
    {
        std::cerr << "Can't start WinSock\n";
        return 1;
    }

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);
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

    std::string message;
    std::cout << "UDP client started. Enter # to exit\n";

    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, message))
            break;

        if (message.empty())
            continue;

        if (message.size() > 1024)
        {
            std::cout << "Message too long\n";
            continue;
        }

        int sent = sendto(client, message.c_str(), static_cast<int>(message.size()), 0,
            reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress));

        if (sent == SOCKET_ERROR)
        {
            std::cerr << "Send error: " << WSAGetLastError() << std::endl;
            break;
        }

        std::cout << "Sent: " << message << std::endl;

        if (message == "#")
            break;
    }

    closesocket(client);
    WSACleanup();
    return 0;
}
