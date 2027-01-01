#include <stdio.h>
#include "http.h"

int main() {
    char path[1024];
    char header[1024];
    int status;

    status = get_path("GET /index.html HTTP/1.1", path);
    printf("GET test: %d\n", status);
    printf("Path: %s\n", path);
    printf("Type: %s\n", get_type(path));

    status = get_path("POST /index.html HTTP/1.1", path);
    printf("\nPOST test: %d\n", status);

    status = get_path("GET /../file.txt HTTP/1.1", path);
    printf("Security test: %d\n", status);

    status = get_path("GET", path);
    printf("Invalid request test: %d\n", status);

    make_header(header, sizeof(header),
                200, "text/plain", 5);

    printf("\nResponse header:\n%s", header);

    return 0;
}