#include <linux/mm.h>
#include <linux/kernel.h>
#include "engine.h"

/*
 * Thresholds tuned to YOUR VM (based on observation)
 * Case 2: ~22–29%
 * Case 3: ~40–60%
 */
#define NORMAL_MAX     35
#define PRESSURE_MAX   50


unsigned long mem_free = 0;
unsigned long mem_total = 0;
unsigned long mem_used_pct = 0;

int mem_state = 0;            /* 0=NORMAL, 1=PRESSURE, 2=THRASHING */
const char *action = "NONE";

static int pressure_cnt = 0;
static int thrash_cnt = 0;

void update_mem_stats(void)
{
    struct sysinfo si;
    unsigned long used;

    si_meminfo(&si);

    mem_total = si.totalram;
    mem_free  = si.freeram;
    used      = mem_total - mem_free;

    mem_used_pct = (used * 100) / mem_total;

    /* -------- State logic with light hysteresis -------- */

    if (mem_used_pct < NORMAL_MAX) {
        pressure_cnt = 0;
        thrash_cnt = 0;
        mem_state = 0;
        action = "NONE";
    }
    else if (mem_used_pct < PRESSURE_MAX) {
        pressure_cnt++;
        thrash_cnt = 0;

        if (pressure_cnt >= 2) {
            mem_state = 1;
            action = "MONITOR";
        }
    }
    else {
        thrash_cnt++;

        if (thrash_cnt >= 2) {
            mem_state = 2;
            action = "REDUCE LOAD";
            printk(KERN_WARNING "mem_engine: THRASHING detected\n");
        }
    }
}
