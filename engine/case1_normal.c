#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SIZE (100 * 1024 * 1024)   // small load

int main()
{
    char *p = malloc(SIZE);
    if (!p) return 1;

    for (size_t i = 0; i < SIZE; i += 4096)
        p[i] = 1;

    while (1) {
        printf("[CASE 1] NORMAL load running\n");
        sleep(2);
    }
}
