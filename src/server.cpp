#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "hash_map.h"

#pragma comment(lib, "ws2_32.lib")

#define PORT 9999
#define BUFFER_SIZE 4096
#define SERVER_PASSWORD "1234"

int main()
{
    HashMap db(100);
    db.loadFromFile("data.db");
    // 1. Winsock
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    // 2. Socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

     // 3. Server Address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
        // 4. Bind & Listen
    if (bind(serverSocket, (sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Bind failed. Port might be busy!" << std::endl;
        return 1;
    }

    listen(serverSocket, SOMAXCONN);
    std::cout << ">>> ASHKA DB SERVER (SECURE MODE) running on PORT " << PORT << " <<<" << std::endl;
    //
    while (true)
    {
        sockaddr_in clientAddr;
        int clientLen = sizeof(clientAddr);
        SOCKET clientSocket = accept(serverSocket, (sockaddr *)&clientAddr, &clientLen);

        std::cout << "[INFO] New Client Connected!" << std::endl;

     
        bool isAuthenticated = false;

        char buffer[BUFFER_SIZE];
        while (true)
        {
            int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);
            if (bytesReceived <= 0)
                break;

            buffer[bytesReceived] = '\0';
            std::string command(buffer);

           
            while (!command.empty() && (command.back() == '\n' || command.back() == '\r'))
            {
                command.pop_back();
            }

            std::cout << "[CMD] Received: " << command << std::endl;

            std::stringstream ss(command);
            std::string action, arg1, arg2;
            ss >> action >> arg1 >> arg2;

            std::string response;

           
            if (action == "AUTH")
            {
                if (arg1 == SERVER_PASSWORD)
                {
                    isAuthenticated = true;
                    response = "OK Authenticated\n";
                }
                else
                {
                    response = "ERROR Wrong Password\n";
                }
            }
            
            else if (!isAuthenticated)
            {
                response = "ERROR Authentication Required (Use: AUTH <password>)\n";
            }
          
            else if (action == "SET")
            {
                if (arg1.empty() || arg2.empty())
                    response = "ERROR Usage: SET <key> <value>\n";
                else
                {
                    db.insert(arg1, arg2);
                    response = "OK\n";
                }
            }
            else if (action == "GET")
            {
                std::string val;
                if (db.get(arg1, val))
                    response = val + "\n";
                else
                    response = "(nil)\n";
            }
            else if (action == "DEL")
            {
                if (db.remove(arg1))
                    response = "OK\n";
                else
                    response = "(nil)\n";
            }
            else if (action == "SAVE")
            { 
                db.saveToFile("data.db");
                response = "OK Database Saved\n";
            }
            else if (action == "DUMP")
            {                               
                response = db.getAllData();
            }
            else
            {
                response = "ERROR Unknown Command\n";
            }

            send(clientSocket, response.c_str(), response.size(), 0);
        }
        closesocket(clientSocket);
        std::cout << "[INFO] Client Disconnected." << std::endl;
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}