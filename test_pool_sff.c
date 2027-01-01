#include "pool.h"
#include <stdio.h>
#include <unistd.h>

void handle_request(Request req) {
    printf("Start: %s - Size: %ld\n",
           req.path, req.size);

    sleep(2);

    printf("Finish: %s\n", req.path);
}

int main() {
    ThreadPool pool;

    if (!init_pool(&pool, 1, 5, "SFF",
                   handle_request)) {
        printf("Pool error\n");
        return 1;
                   }

    Request first = {1, "First", 1000};

    add_request(&pool, first);

    sleep(1);

    Request a = {2, "A", 500};
    Request b = {3, "B", 100};
    Request c = {4, "C", 300};

    add_request(&pool, a);
    add_request(&pool, b);
    add_request(&pool, c);

    free_pool(&pool);

    printf("All requests finished\n");

    return 0;
}