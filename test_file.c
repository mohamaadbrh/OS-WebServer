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

    return 0;
}