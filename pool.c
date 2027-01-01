#include "pool.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now_ms(void) {
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);

    return t.tv_sec * 1000.0 +
           t.tv_nsec / 1000000.0;
}
static void *worker(void *arg) {
    ThreadPool *pool = arg;

    while (1) {
        pthread_mutex_lock(&pool->mutex);

        while (is_empty(&pool->queue) && !pool->stop) {
            pthread_cond_wait(&pool->not_empty,
                              &pool->mutex);
        }

        if (pool->stop && is_empty(&pool->queue)) {
            pthread_mutex_unlock(&pool->mutex);
            break;
        }

        Request req;

        pop_request(&pool->queue, &req, pool->policy);
        pool->total_wait += now_ms() - req.arrival_time;
        pool->started++;
        pthread_cond_signal(&pool->not_full);

        pthread_mutex_unlock(&pool->mutex);

        pool->handler(req);
        pthread_mutex_lock(&pool->mutex);

        pool->total++;

        for (int i = 0; i < pool->thread_count; i++) {
            if (pthread_equal(pthread_self(),
                              pool->threads[i])) {
                pool->worker_counts[i]++;
                break;
                              }
        }

        pthread_mutex_unlock(&pool->mutex);
    }

    return NULL;
}

int init_pool(ThreadPool *pool, int threads,
              int capacity, const char *policy,
              void (*handler)(Request)) {

    if (threads <= 0 || handler == NULL)
        return 0;

    if (strcmp(policy, "FIFO") != 0 &&
        strcmp(policy, "SFF") != 0)
        return 0;

    if (!init_queue(&pool->queue, capacity))
        return 0;

    pool->threads = malloc(threads * sizeof(pthread_t));

    if (pool->threads == NULL) {
        free_queue(&pool->queue);
        return 0;
    }

    pool->thread_count = 0;
    pool->stop = 0;
    pool->handler = handler;

    strcpy(pool->policy, policy);

    if (pthread_mutex_init(&pool->mutex, NULL) != 0) {
        free(pool->threads);
        free_queue(&pool->queue);
        return 0;
    }

    if (pthread_cond_init(&pool->not_empty, NULL) != 0) {
        pthread_mutex_destroy(&pool->mutex);
        free(pool->threads);
        free_queue(&pool->queue);
        return 0;
    }

    if (pthread_cond_init(&pool->not_full, NULL) != 0) {
        pthread_cond_destroy(&pool->not_empty);
        pthread_mutex_destroy(&pool->mutex);
        free(pool->threads);
        free_queue(&pool->queue);
        return 0;
    }
    pool->total = 0;
    pool->started = 0;
    pool->max_queue = 0;
    pool->total_wait = 0;

    pool->worker_counts = calloc(threads, sizeof(int));

    if (pool->worker_counts == NULL) {
        free_pool(pool);
        return 0;
    }
    for (int i = 0; i < threads; i++) {
        if (pthread_create(&pool->threads[i], NULL,
                           worker, pool) != 0) {
            free_pool(pool);
            return 0;
        }

        pool->thread_count++;
    }

    return 1;
}

int add_request(ThreadPool *pool, Request req) {
    pthread_mutex_lock(&pool->mutex);

    while (is_full(&pool->queue) && !pool->stop) {
        pthread_cond_wait(&pool->not_full,
                          &pool->mutex);
    }

    if (pool->stop) {
        pthread_mutex_unlock(&pool->mutex);
        return 0;
    }

    req.arrival_time = now_ms();

    int result = push_request(&pool->queue, req);

    if (pool->queue.count > pool->max_queue)
        pool->max_queue = pool->queue.count;

    pthread_cond_signal(&pool->not_empty);

    pthread_mutex_unlock(&pool->mutex);

    return result;
}

void free_pool(ThreadPool *pool) {
    pthread_mutex_lock(&pool->mutex);

    pool->stop = 1;

    pthread_cond_broadcast(&pool->not_empty);
    pthread_cond_broadcast(&pool->not_full);

    pthread_mutex_unlock(&pool->mutex);

    for (int i = 0; i < pool->thread_count; i++) {
        pthread_join(pool->threads[i], NULL);
    }
    free(pool->worker_counts);
    free(pool->threads);
    free_queue(&pool->queue);

    pthread_mutex_destroy(&pool->mutex);
    pthread_cond_destroy(&pool->not_empty);
    pthread_cond_destroy(&pool->not_full);
}