#include "cache.h"
#include <stdlib.h>
#include <string.h>

void init_cache(Cache *c, size_t capacity) {
    c->items = NULL;
    c->count = 0;
    c->capacity = capacity;
    c->used = 0;

    c->hit = 0;
    c->miss = 0;
    c->eviction = 0;
}

char *get_cache(Cache *c, const char *path, size_t *size) {
    for (int i = 0; i < c->count; i++) {
        if (strcmp(c->items[i].path, path) == 0) {

            CacheItem item = c->items[i];

            char *data = malloc(item.size + 1);

            if (data == NULL)
                return NULL;

            memcpy(data, item.data, item.size);
            data[item.size] = '\0';

            for (int j = i; j < c->count - 1; j++) {
                c->items[j] = c->items[j + 1];
            }

            c->items[c->count - 1] = item;

            c->hit++;
            *size = item.size;

            return data;
        }
    }

    c->miss++;
    return NULL;
}

int put_cache(Cache *c, const char *path,
              const char *data, size_t size) {

    if (c->capacity == 0 || size > c->capacity)
        return 0;

    if (strlen(path) >= 1024)
        return 0;

    for (int i = 0; i < c->count; i++) {
        if (strcmp(c->items[i].path, path) == 0)
            return 1;
    }

    char *copy = malloc(size + 1);

    if (copy == NULL)
        return 0;

    memcpy(copy, data, size);
    copy[size] = '\0';

    CacheItem *temp = realloc(
        c->items,
        (c->count + 1) * sizeof(CacheItem)
    );

    if (temp == NULL) {
        free(copy);
        return 0;
    }

    c->items = temp;

    while (size > c->capacity - c->used) {

        c->used -= c->items[0].size;
        free(c->items[0].data);

        for (int i = 0; i < c->count - 1; i++) {
            c->items[i] = c->items[i + 1];
        }

        c->count--;
        c->eviction++;
    }

    strcpy(c->items[c->count].path, path);

    c->items[c->count].data = copy;
    c->items[c->count].size = size;

    c->count++;
    c->used += size;

    return 1;
}

void free_cache(Cache *c) {
    for (int i = 0; i < c->count; i++) {
        free(c->items[i].data);
    }

    free(c->items);

    c->items = NULL;
    c->count = 0;
    c->used = 0;
}