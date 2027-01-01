#include "server.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int start_server(int port) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("Socket error");
        return -1;
    }

    int opt = 1;

    setsockopt(server_fd, SOL_SOCKET,
               SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address = {0};

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) < 0) {
        perror("Bind error");
        close(server_fd);
        return -1;
             }

    if (listen(server_fd, 128) < 0) {
        perror("Listen error");
        close(server_fd);
        return -1;
    }

    printf("Server started on port %d\n", port);

    return server_fd;
}
int accept_client(int server_fd) {
    int client_fd = accept(server_fd, NULL, NULL);

    if (client_fd < 0) {
        perror("Accept error");
        return -1;
    }

    printf("Client connected\n");

    return client_fd;
}