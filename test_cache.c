#include <stdio.h>
#include <stdlib.h>
#include "cache.h"

int main() {
    Cache c;
    size_t size;
    char *data;

    init_cache(&c, 9);

    put_cache(&c, "A.txt", "AAA", 3);
    put_cache(&c, "B.txt", "BBB", 3);
    put_cache(&c, "C.txt", "CCC", 3);

    data = get_cache(&c, "A.txt", &size);

    if (data != NULL) {
        printf("A.txt: %s\n", data);
        free(data);
    }

    put_cache(&c, "D.txt", "DDD", 3);

    printf("\nCache files:\n");

    for (int i = 0; i < c.count; i++) {
        printf("%s\n", c.items[i].path);
    }

    data = get_cache(&c, "B.txt", &size);

    if (data == NULL)
        printf("\nB.txt not found\n");

    free(data);

    printf("\nHit: %d\n", c.hit);
    printf("Miss: %d\n", c.miss);
    printf("Eviction: %d\n", c.eviction);

    free_cache(&c);

    return 0;
}