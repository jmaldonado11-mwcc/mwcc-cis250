#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    /*
     * Make socket
     * IPv4, 2way connection, single protocol
     */
    int server_fd, new_socket;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Socket Failed!");
        exit(1);
    }

    //Enable address reuse
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt Failed!");
        close(server_fd);
        exit(1);
    }

    // Create address.
    struct sockaddr_in address;

    // Set type to IPv4
    address.sin_family = AF_INET;

    // Listen on all available net interfaces
    address.sin_addr.s_addr = INADDR_ANY;

    // Set port, reverse byte order of hex port num
    address.sin_port = htons(PORT);

    // Bind address to file descriptor
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind Failed!");
        close(server_fd);
        exit(1);
    }

    // Listen for connections
    if (listen(server_fd, 3) < 0)
    {
        perror("Listen Failed!");
        close(server_fd);
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Outer loop to keep server going
    while (1)
    {
        // Accept connection
        int addrlen = sizeof(address);
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (new_socket < 0)
        {
            perror("Accept Failed!");
            exit(1);
        }

        printf("Client connected!\n");

        while (1)
        {
            char buffer[1024] = {0};
            int bytes_read = recv(new_socket, buffer, sizeof(buffer) - 1, 0);

            // Break loop if client disconnects
            if (bytes_read <= 0)
            {
                if (bytes_read < 0)
                {
                    perror("Recv Failed!");
                }
                else
                {
                    printf("Client disconnected!\n");
                }
                break;
            }

            printf("Received: %s", buffer);

            // Repeat to client
            if (send(new_socket, buffer, bytes_read, 0) < 0)
            {
                perror("Send Failed!");
                break;
            }
        }

        // Close before new client
        close(new_socket);
    }

    // Cleanup
    close(server_fd);
    return 0;
}
