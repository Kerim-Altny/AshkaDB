#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "127.0.0.1" 
#define PORT 9999
#define BUFFER_SIZE 4096

int main() {
    // 1. Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    // 2. Socket 
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed." << std::endl;
        WSACleanup();
        return 1;
    }

    // 3. Server Address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // 4. Connect to Server
    std::cout << "Connecting to server..." << std::endl;
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Connection failed! Is the server running?" << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    std::cout << ">>> CONNECTED TO ASHKA DB <<<" << std::endl;
    std::cout << "Commands:  AUTH <password> | SET <key> <value> | GET <key> | DEL <key> | SAVE | DUMP | EXIT" << std::endl;

    // 5. Messaging Loop
    char buffer[BUFFER_SIZE];
    std::string userInput;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, userInput); 

        if (userInput == "exit") break;

        // Send Message to Server
        send(clientSocket, userInput.c_str(), userInput.size(), 0);

        // Wait for Response (Blocks until server responds)
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0'; // Null-terminate the string
            std::cout << "[SERVER]: " << buffer; // Server already sends \n
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}