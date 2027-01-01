#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

int get_path(const char *request, char *path);
const char *get_type(const char *path);

int make_header(char *header, size_t capacity,
                int status, const char *type,
                size_t size);

#endif