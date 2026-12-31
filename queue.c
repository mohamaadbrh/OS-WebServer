#include "queue.h"
#include <stdlib.h>
#include <string.h>

int init_queue(Queue *q, int capacity) {
    if (capacity <= 0)
        return 0;

    q->items = calloc(capacity, sizeof(Request));

    if (q->items == NULL)
        return 0;

    q->capacity = capacity;
    q->count = 0;

    return 1;
}

int is_full(Queue *q) {
    return q->count == q->capacity;
}

int is_empty(Queue *q) {
    return q->count == 0;
}

int push_request(Queue *q, Request req) {
    if (is_full(q))
        return 0;

    q->items[q->count] = req;
    q->count++;

    return 1;
}

int pop_request(Queue *q, Request *req, const char *policy) {
    if (is_empty(q))
        return 0;

    int index = 0;

    if (strcmp(policy, "SFF") == 0) {
        for (int i = 1; i < q->count; i++) {
            if (q->items[i].size < q->items[index].size) {
                index = i;
            }
        }
    }

    *req = q->items[index];

    for (int i = index; i < q->count - 1; i++) {
        q->items[i] = q->items[i + 1];
    }

    q->count--;

    return 1;
}

void free_queue(Queue *q) {
    free(q->items);
    q->items = NULL;
    q->count = 0;
    q->capacity = 0;
}