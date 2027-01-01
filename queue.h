#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int client;
    char path[1024];
    long size;
    double arrival_time;
} Request;

typedef struct {
    Request *items;
    int capacity;
    int count;
} Queue;

int init_queue(Queue *q, int capacity);
int is_full(Queue *q);
int is_empty(Queue *q);
int push_request(Queue *q, Request req);
int pop_request(Queue *q, Request *req, const char *policy);
void free_queue(Queue *q);

#endif