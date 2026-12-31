#ifndef CACHE_H
#define CACHE_H

#include <stddef.h>

typedef struct {
    char path[1024];
    char *data;
    size_t size;
} CacheItem;

typedef struct {
    CacheItem *items;
    int count;
    size_t capacity;
    size_t used;

    int hit;
    int miss;
    int eviction;
} Cache;

void init_cache(Cache *c, size_t capacity);
char *get_cache(Cache *c, const char *path, size_t *size);
int put_cache(Cache *c, const char *path,
              const char *data, size_t size);
void free_cache(Cache *c);

#endif