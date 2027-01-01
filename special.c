#include "special.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

int get_spin_ms(const char *path) {
    if (strncmp(path, "/spin?ms=", 9) != 0)
        return -1;

    const char *p = path + 9;

    if (*p == '\0')
        return -1;

    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] < '0' || p[i] > '9')
            return -1;
    }

    errno = 0;
    long ms = strtol(p, NULL, 10);

    if (errno != 0 || ms < 0 || ms > INT_MAX)
        return -1;

    return (int)ms;
}

int make_stats(char *body, size_t capacity,
               int total, int *workers, int threads,
               int queue_size, int max_queue,
               double avg_wait,
               int hit, int miss, int eviction) {

    int n = snprintf(body, capacity,
        "Total requests: %d\n"
        "Queue size: %d\n"
        "Max queue: %d\n"
        "Average wait: %.2f ms\n"
        "Hit: %d\n"
        "Miss: %d\n"
        "Eviction: %d\n",
        total, queue_size, max_queue,
        avg_wait, hit, miss, eviction);

    if (n < 0 || (size_t)n >= capacity)
        return -1;

    for (int i = 0; i < threads; i++) {
        int k = snprintf(body + n, capacity - n,
            "Thread %d: %d\n", i + 1, workers[i]);

        if (k < 0 || (size_t)k >= capacity - n)
            return -1;

        n += k;
    }

    return n;
}