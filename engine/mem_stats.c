#include <linux/mm.h>
#include <linux/kernel.h>
#include <linux/sysinfo.h>
#include <linux/sched/signal.h>
#include "engine.h"

#define NORMAL_MAX     35
#define PRESSURE_MAX   50

#define MAX_CANDIDATES 3
#define SIZE_THRESHOLD_MB 200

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

/* ===============================
   Control candidates
   =============================== */
int candidate_pids[MAX_CANDIDATES];
char candidate_names[MAX_CANDIDATES][TASK_COMM_LEN];
int candidate_count = 0;

/* Hysteresis counters */
static int pressure_cnt = 0;
static int thrash_cnt = 0;

/* ===============================
   Process load + candidate logic
   =============================== */
void update_process_load(void)
{
    struct task_struct *task;

    total_processes = 0;
    heavy_processes = 0;
    candidate_count = 0;

    for_each_process(task) {
        unsigned long vm_now = 0;

        total_processes++;

        if (!task->mm)
            continue;

        vm_now = task->mm->total_vm; /* KB */

        /* Size-based heavy process count */
        if (vm_now > (SIZE_THRESHOLD_MB * 1024))
            heavy_processes++;

        /* ===============================
           FINAL POLICY (KERNEL-SAFE)
           =============================== */

        if (
            /* NORMAL / PRESSURE → size-based */
            (mem_state != 2 &&
             vm_now > (SIZE_THRESHOLD_MB * 1024)) ||

            /* THRASHING → runnable user processes */
            (mem_state == 2 &&
             task_is_running(task))
           )
        {
            if (candidate_count < MAX_CANDIDATES) {
                candidate_pids[candidate_count] = task->pid;
                strncpy(candidate_names[candidate_count],
                        task->comm, TASK_COMM_LEN);
                candidate_names[candidate_count][TASK_COMM_LEN - 1] = '\0';
                candidate_count++;
            }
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

    /* -------- State logic with hysteresis -------- */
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
                   "mem_engine: THRASHING detected (policy-based control)\n");
        }
    }
}
