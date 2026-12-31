
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>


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

    return 0;
}
