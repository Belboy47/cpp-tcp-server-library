#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

#pragma comment(lib, "ws2_32.lib") // Link with Winsock library

bool send_message(SOCKET client_socket, const char *message)
{
    int bytes_send = send(client_socket, message, strlen(message), 0);

    if (bytes_send == SOCKET_ERROR)
    {
        std::cerr << "Send failed " << WSAGetLastError() << std::endl;
        return false;
    }
    std::cout << "Sent " << bytes_send << " bytes" << std::endl;
    return true;
}

int main()
{

    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0)
    {
        std::cerr << "WSAStartup failed: " << result << std::endl;
    }

    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in server_address;

    server_address.sin_family = AF_INET;

    server_address.sin_port = htons(40000);

    const char *ip_addr = "127.0.0.1";

    inet_pton(AF_INET, ip_addr, &server_address.sin_addr);

    int server_address_len = sizeof(server_address);

    if (connect(client_socket, (const sockaddr *)&server_address, sizeof(server_address)) < 0)
        std::cerr << "Could not connect" << std::endl;

    printf("its working\n");

    const char *msg = "hello";


    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get(); // Wait for user input

    send_message(client_socket, msg);

    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get(); // Wait for user input

    WSACleanup();
}