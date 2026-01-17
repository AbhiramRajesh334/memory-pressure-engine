#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SIZE (350 * 1024 * 1024)   // medium load

int main()
{
    while (1) {
        char *p = malloc(SIZE);
        if (!p) return 1;

        for (size_t i = 0; i < SIZE; i += 4096)
            p[i] = 1;

        printf("[CASE 2] PRESSURE load\n");
        sleep(3);

        free(p);
        sleep(2);
    }
}
