#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define A (700 * 1024 * 1024)
#define B (400 * 1024 * 1024)

int main()
{
    while (1) {
        char *x = malloc(A);
        char *y = malloc(B);
        if (!x || !y) return 1;

        for (size_t i = 0; i < A; i += 4096) x[i] = 1;
        for (size_t i = 0; i < B; i += 4096) y[i] = 1;

        printf("[CASE 3] THRASHING load\n");
        sleep(2);

        free(y);
        sleep(1);
        free(x);
    }
}
