#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    printf("Case 1: Normal workload started\n");

    // Allocate ~40 MB only (demo-safe NORMAL load)
    void *p = malloc(40 * 1024 * 1024);
    if (!p) {
        perror("malloc failed");
        return 1;
    }

    // Touch memory to force real allocation
    memset(p, 0, 40 * 1024 * 1024);

    // Stay alive for observation
    while (1) {
        sleep(5);
    }

    return 0;
}
