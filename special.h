#ifndef SPECIAL_H
#define SPECIAL_H

#include <stddef.h>

int get_spin_ms(const char *path);

int make_stats(char *body, size_t capacity,
               int total, int *workers, int threads,
               int queue_size, int max_queue,
               double avg_wait,
               int hit, int miss, int eviction);

#endif