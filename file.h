#ifndef FILE_H
#define FILE_H

#include <stddef.h>

long get_file_size(const char *path);

char *read_file(const char *path, size_t *size);

#endif