#include "pool.h"
#include <stdlib.h>
#include <string.h>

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

        pthread_cond_signal(&pool->not_full);

        pthread_mutex_unlock(&pool->mutex);

        pool->handler(req);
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

    int result = push_request(&pool->queue, req);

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

    free(pool->threads);
    free_queue(&pool->queue);

    pthread_mutex_destroy(&pool->mutex);
    pthread_cond_destroy(&pool->not_empty);
    pthread_cond_destroy(&pool->not_full);
}