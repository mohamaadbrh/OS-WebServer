
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "server.h"
#include "http.h"
#include "pool.h"
#include "file.h"
#include "cache.h"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/stat.h>

int read_number(const char *text) {
    char *end;
    errno = 0;
    long n = strtol(text, &end, 10);

    if (errno != 0 || end == text || *end != '\0' ||
        n < 0 || n > INT_MAX) {
        return -1;
        }

    return (int)n;
}
Cache cache;
ThreadPool pool;

pthread_mutex_t cache_mutex = PTHREAD_MUTEX_INITIALIZER;

int send_all(int client, const char *data, size_t size) {
    while (size > 0) {
        ssize_t n = send(client, data, size, MSG_NOSIGNAL);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
            return 0;

        data += n;
        size -= n;
    }

    return 1;
}

void send_response(int client, int status,
                   const char *type,
                   const char *data, size_t size) {

    char header[1024];

    int n = make_header(header, sizeof(header),
                        status, type, size);

    if (n > 0) {
        if (send_all(client, header, n))
            send_all(client, data, size);
    }
}

void handle_request(Request req) {

    size_t size;

    pthread_mutex_lock(&cache_mutex);

    char *data = load_file(&cache, req.path, &size);

    pthread_mutex_unlock(&cache_mutex);

    if (data == NULL) {
        send_response(req.client, 404,
                      "text/plain", "Not Found", 9);
    } else {
        send_response(req.client, 200,
                      get_type(req.path), data, size);

        free(data);
    }

    close(req.client);
}

int main(int argc, char *argv[]) {

    const char *dir = ".";
    int port = 10000;
    int tedad_thread = 1;
    int zarfiat_buffer = 1;
    const char *policy = "FIFO";
    int cachekb = 0;

    for (int i = 1; i < argc; i += 2) {

        if (i + 1 >= argc) {
            fprintf(stderr, "Missing option value\n");
            return 1;
        }

        const char *value = argv[i + 1];

        if (strcmp(argv[i], "-d") == 0)
            dir = value;

        else if (strcmp(argv[i], "-p") == 0)
            port = read_number(value);

        else if (strcmp(argv[i], "-t") == 0)
            tedad_thread = read_number(value);

        else if (strcmp(argv[i], "-b") == 0)
            zarfiat_buffer = read_number(value);

        else if (strcmp(argv[i], "-s") == 0)
            policy = value;

        else if (strcmp(argv[i], "-c") == 0)
            cachekb = read_number(value);

        else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            return 1;
        }
    }

    if (dir[0] == '\0' || port < 1024 || port > 65535 ||
        tedad_thread < 1 || zarfiat_buffer < 1 ||
        cachekb < 0 ||
        (strcmp(policy, "FIFO") != 0 &&
         strcmp(policy, "SFF") != 0)) {

        fprintf(stderr, "Invalid settings\n");
        return 1;
         }

    printf("Directory: %s\n", dir);
    printf("Port: %d\n", port);
    printf("Threads: %d\n", tedad_thread);
    printf("Buffer: %d\n", zarfiat_buffer);
    printf("Policy: %s\n", policy);
    printf("Cache: %d KB\n", cachekb);

    if (chdir(dir) != 0) {
        perror("Directory error");
        return 1;
    }

    init_cache(&cache, (size_t)cachekb * 1024);

    int server_fd = start_server(port);

    if (server_fd == -1) {
        free_cache(&cache);
        return 1;
    }

    if (!init_pool(&pool, tedad_thread,
                   zarfiat_buffer, policy,
                   handle_request)) {

        printf("Pool error\n");
        close(server_fd);
        free_cache(&cache);
        return 1;
    }

    while (1) {

        int client = accept_client(server_fd);

        if (client == -1)
            continue;

        struct timeval timeout = {5, 0};

        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
                   &timeout, sizeof(timeout));

        setsockopt(client, SOL_SOCKET, SO_SNDTIMEO,
                   &timeout, sizeof(timeout));

        char buffer[4096];
        int used = 0;

        buffer[0] = '\0';

        while (used < sizeof(buffer) - 1) {
            int n = recv(client, buffer + used,
                         sizeof(buffer) - 1 - used, 0);

            if (n <= 0)
                break;

            used += n;
            buffer[used] = '\0';

            if (strstr(buffer, "\r\n\r\n") != NULL)
                break;
        }

        if (used == 0) {
            close(client);
            continue;
        }

        Request req = {0};

        req.client = client;

        int status = 400;

        if (strstr(buffer, "\r\n\r\n") != NULL)
            status = get_path(buffer, req.path);

        if (status != 200) {
            send_response(client, status,
                          "text/plain", "Error", 5);

            close(client);
            continue;
        }

        if (strcmp(req.path, "/") == 0)
            strcpy(req.path, "/index.html");

        memmove(req.path, req.path + 1,
                strlen(req.path));

        struct stat info;

        if (stat(req.path, &info) != 0 ||
            !S_ISREG(info.st_mode)) {

            send_response(client, 404,
                          "text/plain", "Not Found", 9);

            close(client);
            continue;
        }

        req.size = get_file_size(req.path);

        if (req.size < 0) {
            send_response(client, 404,
                          "text/plain", "Not Found", 9);

            close(client);
            continue;
        }

        if (!add_request(&pool, req))
            close(client);
    }

    free_pool(&pool);
    free_cache(&cache);
    close(server_fd);

    return 0;}
