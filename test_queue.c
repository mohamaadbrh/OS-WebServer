#include <stdio.h>
#include "queue.h"

void test_queue(const char *policy) {
    Queue q;
    Request req;

    if (!init_queue(&q, 3)) {
        printf("Queue error\n");
        return;
    }

    Request a = {1, "A.txt", 500};
    Request b = {2, "B.txt", 100};
    Request c = {3, "C.txt", 300};

    push_request(&q, a);
    push_request(&q, b);
    push_request(&q, c);

    printf("\n%s test:\n", policy);

    while (!is_empty(&q)) {
        pop_request(&q, &req, policy);
        printf("%s - %ld\n", req.path, req.size);
    }

    free_queue(&q);
}

int main() {
    test_queue("FIFO");
    test_queue("SFF");

    return 0;
}