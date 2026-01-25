#include <linux/mm.h>
#include <linux/kernel.h>
#include <linux/sysinfo.h>
#include <linux/sched/signal.h>
#include "engine.h"

#define NORMAL_MAX     35
#define PRESSURE_MAX   50

/* ===============================
   Memory statistics
   =============================== */
unsigned long mem_free = 0;
unsigned long mem_total = 0;
unsigned long mem_used_pct = 0;

/* ===============================
   Memory state
   =============================== */
/* 0 = NORMAL, 1 = PRESSURE, 2 = THRASHING */
int mem_state = 0;
const char *action = "NONE";

/* ===============================
   Process load (multiprogramming)
   =============================== */
int total_processes = 0;
int heavy_processes = 0;
const char *load_state = "NORMAL";

/* Hysteresis counters */
static int pressure_cnt = 0;
static int thrash_cnt = 0;

/* ===============================
   Process load logic
   =============================== */
void update_process_load(void)
{
    struct task_struct *task;

    total_processes = 0;
    heavy_processes = 0;

    for_each_process(task) {
        total_processes++;

        /* ~200 MB threshold */
        if (task->mm && task->mm->total_vm > (200 * 1024)) {
            heavy_processes++;
        }
    }

    if (heavy_processes >= 3)
        load_state = "OVERCOMMITTED";
    else if (heavy_processes >= 1)
        load_state = "HIGH";
    else
        load_state = "NORMAL";
}

/* ===============================
   Memory statistics logic
   =============================== */
void update_mem_stats(void)
{
    struct sysinfo si;
    unsigned long used;

    si_meminfo(&si);

    mem_total = si.totalram;
    mem_free  = si.freeram;
    used      = mem_total - mem_free;
    mem_used_pct = (used * 100) / mem_total;

    /* Update process load FIRST */
    update_process_load();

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
            printk(KERN_WARNING
                   "mem_engine: THRASHING detected (high memory + process load)\n");
        }
    }
}
