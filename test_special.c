#include <stdio.h>
#include "special.h"

int main() {

    printf("Spin test:\n");

    printf("1000: %d\n", get_spin_ms("/spin?ms=1000"));
    printf("500: %d\n", get_spin_ms("/spin?ms=500"));
    printf("0: %d\n", get_spin_ms("/spin?ms=0"));
    printf("-20: %d\n", get_spin_ms("/spin?ms=-20"));
    printf("abc: %d\n", get_spin_ms("/spin?ms=abc"));
    printf("Empty: %d\n", get_spin_ms("/spin?ms="));

    printf("\nStats test:\n");

    char body[1024];

    int workers[3] = {4, 3, 3};

    int n = make_stats(body, sizeof(body),
                       10, workers, 3,
                       2, 5, 12.5,
                       4, 3, 1);

    if (n >= 0)
        printf("%s", body);
    else
        return 1;

    return 0;
}