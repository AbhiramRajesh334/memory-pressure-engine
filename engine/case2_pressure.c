#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define STEP_MB 20
#define MAX_MB 300

int main() {
    printf("Case 2: Pressure workload started\n");

    for (int allocated = 0; allocated < MAX_MB; allocated += STEP_MB) {
        void *p = malloc(STEP_MB * 1024 * 1024);
        if (!p) {
            perror("malloc failed");
            break;
        }

        memset(p, 0, STEP_MB * 1024 * 1024);
        printf("Allocated %d MB\n", allocated + STEP_MB);
        sleep(1);
    }

    // Hold memory steady
    while (1) {
        sleep(5);
    }

    return 0;
}
