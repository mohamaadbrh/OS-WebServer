#include <stdio.h>
#include <stdlib.h>
#include "file.h"

int main() {
    FILE *f = fopen("sample.txt", "w");

    if (f == NULL)
        return 1;

    fprintf(f, "Hello World");
    fclose(f);

    long file_size = get_file_size("sample.txt");

    printf("File size: %ld bytes\n", file_size);

    size_t size;
    char *data = read_file("sample.txt", &size);

    if (data != NULL) {
        printf("File content: %s\n", data);
        printf("Read size: %zu bytes\n", size);

        free(data);
    }

    remove("sample.txt");

    if (get_file_size("sample.txt") == -1)
        printf("File not found\n");

    printf("\nCache and file test:\n");

    Cache c;
    init_cache(&c, 1024);

    f = fopen("cache_sample.txt", "wb");

    if (f == NULL) {
        free_cache(&c);
        return 1;
    }

    fprintf(f, "Hello Cache");
    fclose(f);

    data = load_file(&c, "cache_sample.txt", &size);

    if (data != NULL) {
        printf("First request: %s\n", data);
        free(data);
    }

    data = load_file(&c, "cache_sample.txt", &size);

    if (data != NULL) {
        printf("Second request: %s\n", data);
        free(data);
    }

    printf("Hit: %d\n", c.hit);
    printf("Miss: %d\n", c.miss);
    printf("Eviction: %d\n", c.eviction);

    free_cache(&c);
    remove("cache_sample.txt");

    return 0;
}