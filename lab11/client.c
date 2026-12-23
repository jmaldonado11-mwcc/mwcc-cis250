#include <arpa/inet.h> // htons, inet_pton
#include <netinet/in.h> // sockaddr_in
#include <stdio.h> // printf, perror, fgets
#include <stdlib.h> // exit
#include <string.h> // strlen, strcmp, strncmp
#include <sys/socket.h> // socket, connect, send, recv
#include <unistd.h> // close

#define IP_ADDR "127.0.0.1"
#define PORT 8080

int main()
{
    // Create the socket.
    int sock = 0;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed!");
        exit(1);
    }

    // Connect to the server.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, IP_ADDR, &server_addr.sin_addr) <= 0)
    {
        perror("Invalid Address!");
        close(sock);
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection Failure!");
        close(sock);
        exit(1);
    }

    // Input loop
    while (1)
    {
        char message[1024] = {0};
        printf("Enter message: ");

        if (fgets(message, sizeof(message), stdin) == NULL)
        {
            break;
        }

        // Exit if user types "exit" or "quit"
        if (strcmp(message, "exit\n") == 0 || strcmp(message, "quit\n") == 0 ||
            strcmp(message, "exit") == 0 || strcmp(message, "quit") == 0)
        {
            break;
        }

        // Send message to server
        if (send(sock, message, strlen(message), 0) < 0)
        {
            perror("Send failed!");
            break;
        }

        // Receive serv response.
        char buffer[1024] = {0};
        int bytes_received = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0)
        {
            if (bytes_received < 0)
            {
                perror("Receive failed!");
            }
            else
            {
                printf("Server disconnected!\n");
            }
            break;
        }

        printf("Received: %s", buffer);
    }

    // Cleanup
    close(sock);
    return 0;
}
