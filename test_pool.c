#include "pool.h"
#include <stdio.h>
#include <unistd.h>

void handle_request(Request req) {

    printf("Start: %s\n", req.path);

    sleep(2);

    printf("Finish: %s\n", req.path);
}

int main() {
    ThreadPool pool;

    if (!init_pool(&pool, 3, 5, "FIFO",
                   handle_request)) {
        printf("Pool error\n");
        return 1;
                   }

    for (int i = 1; i <= 6; i++) {
        Request req = {0};

        req.client = i;
        req.size = i * 100;

        sprintf(req.path, "Request %d", i);

        add_request(&pool, req);
    }

    free_pool(&pool);

    printf("All requests finished\n");

    return 0;
}