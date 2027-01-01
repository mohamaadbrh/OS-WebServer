#include "http.h"
#include <stdio.h>
#include <string.h>

int get_path(const char *request, char *path) {
    char method[16];
    char version[16];

    if (sscanf(request, "%15s %1023s %15s",
               method, path, version) != 3)
        return 400;

    if (strcmp(method, "GET") != 0)
        return 501;

    if (path[0] != '/')
        return 400;

    if (strstr(path, "..") != NULL)
        return 403;

    return 200;
}

const char *get_type(const char *path) {
    const char *ext = strrchr(path, '.');

    if (ext == NULL)
        return "application/octet-stream";

    if (strcmp(ext, ".html") == 0)
        return "text/html";

    if (strcmp(ext, ".txt") == 0)
        return "text/plain";

    if (strcmp(ext, ".jpg") == 0)
        return "image/jpeg";

    if (strcmp(ext, ".png") == 0)
        return "image/png";

    if (strcmp(ext, ".css") == 0)
        return "text/css";

    if (strcmp(ext, ".js") == 0)
        return "application/javascript";

    return "application/octet-stream";
}

int make_header(char *header, size_t capacity,
                int status, const char *type,
                size_t size) {

    const char *message;

    switch (status) {
    case 200:
        message = "OK";
        break;
    case 400:
        message = "Bad Request";
        break;
    case 403:
        message = "Forbidden";
        break;
    case 404:
        message = "Not Found";
        break;
    case 501:
        message = "Not Implemented";
        break;
    default:
        message = "Internal Server Error";
        break;
    }

    int n = snprintf(header, capacity,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n\r\n",
        status, message, type, size);

    if (n < 0 || (size_t)n >= capacity)
        return -1;

    return n;
}