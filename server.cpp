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
    // Create server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }

    // server address structure
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to IP and port
    if (bind(server_fd, (sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // Put socket in listening mode
    if (listen(server_fd, 3) < 0)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }
    cout << "Server waiting on port 8080...\n";

    // Accept client connection
    int client_socket = accept(server_fd, nullptr, nullptr);
    if (client_socket < 0)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }
    cout << "Client connected!\n";
    cout << "Type exit to end chat.\n";

    // Chat loop
    char buffer[1024];
    while (true)
    {
        memset(buffer, 0, sizeof(buffer));

        int bytes = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes <= 0)
        {
            cout << "Client disconnected.\n";
            break;
        }

        cout << "Client: " << buffer << endl;

        if (strcmp(buffer, "exit") == 0)
        {
            break;
        }

        cout << "Server: ";
        cin.getline(buffer, sizeof(buffer));

        if (send(client_socket, buffer, strlen(buffer) + 1, 0) < 0)
        {
            perror("send");
            break;
        }

        if (strcmp(buffer, "exit") == 0)
        {
            break;
        }
    }

    // Close sockets
    close(client_socket);
    close(server_fd);
    return 0;
}