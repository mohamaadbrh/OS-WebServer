#include "server.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    int server_fd = start_server(10000);

    if (server_fd == -1) {
        return 1;
    }

    printf("Socket test successful\n");

    close(server_fd);

    return 0;
}