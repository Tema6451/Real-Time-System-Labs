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

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);
    if (server == INVALID_SOCKET)
    {
        std::cerr << "Can't create socket\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(54000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) == SOCKET_ERROR)
    {
        std::cerr << "Bind error: " << WSAGetLastError() << std::endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    std::cout << "UDP server started on port 54000\n";

    char buffer[1024];

    while (true)
    {
        sockaddr_in client{};
        int clientSize = sizeof(client);

        int bytesReceived = recvfrom(server, buffer, sizeof(buffer), 0,
            reinterpret_cast<sockaddr*>(&client), &clientSize);

        if (bytesReceived == SOCKET_ERROR)
        {
            std::cerr << "Receive error: " << WSAGetLastError() << std::endl;
            break;
        }

        char clientIp[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client.sin_addr, clientIp, sizeof(clientIp));

        std::string message(buffer, bytesReceived);
        std::cout << clientIp << ":" << ntohs(client.sin_port) << " > " << message << std::endl;

        if (message == "#")
        {
            std::cout << "UDP server stopped\n";
            break;
        }
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
