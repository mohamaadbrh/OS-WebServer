#include "server.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>

int main() {
    int server_fd = start_server(10000);

    if (server_fd == -1) {
        return 1;
    }

    printf("Waiting for client...\n");

    int client_fd = accept_client(server_fd);

    if (client_fd == -1) {
        close(server_fd);
        return 1;
    }

    char buffer[4096];

    int n = recv(client_fd, buffer,
                 sizeof(buffer) - 1, 0);

    if (n > 0) {
        buffer[n] = '\0';

        printf("Request:\n%s\n", buffer);

        const char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 11\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Hello World";

        send(client_fd, response,
             strlen(response), 0);
    }

    close(client_fd);
    close(server_fd);

    return 0;
}