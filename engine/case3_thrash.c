#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define CHUNK_MB 50

int main() {
    printf("Case 3: Thrashing workload started\n");

    while (1) {
        void *p = malloc(CHUNK_MB * 1024 * 1024);
        if (!p) {
            perror("malloc failed");
            break;
        }

        memset(p, 0, CHUNK_MB * 1024 * 1024);
        printf("Allocated another %d MB\n", CHUNK_MB);
        sleep(1);
    }

    return 0;
}
