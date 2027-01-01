#include "file.h"
#include <stdio.h>
#include <stdlib.h>

long get_file_size(const char *path) {
    FILE *f = fopen(path, "rb");

    if (f == NULL)
        return -1;

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -1;
    }

    long size = ftell(f);

    fclose(f);

    return size;
}

char *read_file(const char *path, size_t *size) {
    *size = 0;

    FILE *f = fopen(path, "rb");

    if (f == NULL)
        return NULL;

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }

    long n = ftell(f);

    if (n < 0) {
        fclose(f);
        return NULL;
    }

    rewind(f);

    char *data = malloc((size_t)n + 1);

    if (data == NULL) {
        fclose(f);
        return NULL;
    }

    if (fread(data, 1, (size_t)n, f) != (size_t)n) {
        free(data);
        fclose(f);
        return NULL;
    }

    data[n] = '\0';

    *size = (size_t)n;

    fclose(f);

    return data;
}
char *load_file(Cache *c, const char *path,
                size_t *size) {

    char *data = get_cache(c, path, size);

    if (data != NULL)
        return data;

    data = read_file(path, size);

    if (data == NULL)
        return NULL;

    put_cache(c, path, data, *size);

    return data;
}