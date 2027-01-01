#ifndef FILE_H
#define FILE_H

#include <stddef.h>
#include "cache.h"

long get_file_size(const char *path);

char *read_file(const char *path, size_t *size);

char *load_file(Cache *c, const char *path,
                size_t *size);

#endif