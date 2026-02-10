#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define CHUNK_MB 50

int main() {
    printf("Case 3: Thrashing workload started (demo version)\n");

    while (1) {
        void *p = malloc(CHUNK_MB * 1024 * 1024);
        if (!p) {
            perror("malloc failed");
            continue;
        }

        memset(p, 0, CHUNK_MB * 1024 * 1024);
        printf("Allocated another %d MB\n", CHUNK_MB);

        /*
         * CPU busy loop to keep process RUNNABLE.
         * This ensures the kernel module selects it
         * as a control candidate during scans.
         */
        for (volatile long i = 0; i < 200000000; i++);

        /*
         * Very short sleep to avoid freezing the system,
         * but not long enough to make the process sleep-state.
         */
        usleep(10000); // 10 ms
    }

    return 0;
}
