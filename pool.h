#ifndef POOL_H
#define POOL_H

#include <pthread.h>
#include "queue.h"

typedef struct {
    Queue queue;

    pthread_t *threads;
    int thread_count;
    int total;
    int started;
    int *worker_counts;
    int max_queue;
    double total_wait;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;

    int stop;
    char policy[10];

    void (*handler)(Request);

} ThreadPool;

int init_pool(ThreadPool *pool, int threads,
              int capacity, const char *policy,
              void (*handler)(Request));

int add_request(ThreadPool *pool, Request req);

void free_pool(ThreadPool *pool);

#endif