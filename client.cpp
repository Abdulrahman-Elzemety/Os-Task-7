#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
using namespace std;

#define PORT 8080

int main()
{
    // Create client socket
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0)
    {
        perror("socket");
        return 1;
    }

    // server address structure
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Read server IP address
    char ip[100];
    cout << "Enter server IP: ";
    cin.getline(ip, sizeof(ip));

    // Convert IP address
    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0)
    {
        cout << "Invalid IP address\n";
        close(client_fd);
        return 1;
    }

    // Connect to server
    if (connect(client_fd, (sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("connect");
        close(client_fd);
        return 1;
    }
    cout << "Connected to server!\n";
    cout << "Type exit to end chat.\n";

    // Chat loop
    char buffer[1024];
    while (true)
    {
        cout << "Client: ";
        cin.getline(buffer, sizeof(buffer));

        if (send(client_fd, buffer, strlen(buffer) + 1, 0) < 0)
        {
            perror("send");
            break;
        }

        if (strcmp(buffer, "exit") == 0)
        {
            break;
        }

        memset(buffer, 0, sizeof(buffer));
        
        int bytes = recv(client_fd, buffer, sizeof(buffer), 0);
        if (bytes <= 0)
        {
            cout << "Server disconnected.\n";
            break;
        }

        cout << "Server: " << buffer << endl;

        if (strcmp(buffer, "exit") == 0)
        {
            break;
        }
    }

    // Close socket
    close(client_fd);
    return 0;
}