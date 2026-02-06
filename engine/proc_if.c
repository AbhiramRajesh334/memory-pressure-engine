#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "engine.h"

#define PROC_NAME "mem_engine"

/* ===============================
   /proc show function
   =============================== */
static int mem_engine_proc_show(struct seq_file *m, void *v)
{
    int i;

    /* Ensure stats are updated on every read */
    update_mem_stats();

    /* ---- Header ---- */
    seq_printf(m, "==============================\n");
    seq_printf(m, "  MEMORY MANAGEMENT MONITOR\n");
    seq_printf(m, "==============================\n\n");

    /* ---- Memory Statistics ---- */
    seq_printf(m, "Memory Statistics\n");
    seq_printf(m, "-----------------\n");
    seq_printf(m, "Total RAM        : %lu\n", mem_total);
    seq_printf(m, "Free RAM         : %lu\n", mem_free);
    seq_printf(m, "Used Memory %%    : %lu\n\n", mem_used_pct);

    /* ---- Memory State ---- */
    seq_printf(m, "Memory State\n");
    seq_printf(m, "------------\n");
    if (mem_state == 0)
        seq_printf(m, "Current State    : NORMAL\n");
    else if (mem_state == 1)
        seq_printf(m, "Current State    : PRESSURE\n");
    else
        seq_printf(m, "Current State    : THRASHING\n");

    seq_printf(m, "Action           : %s\n\n", action);

    /* ---- Process Load Analysis ---- */
    seq_printf(m, "Process Load Analysis\n");
    seq_printf(m, "---------------------\n");
    seq_printf(m, "Total Processes  : %d\n", total_processes);
    seq_printf(m, "Heavy Processes  : %d\n", heavy_processes);
    seq_printf(m, "Load State       : %s\n\n", load_state);

    /* ---- Control Candidates (NEW) ---- */
    if (mem_state != 0 && candidate_count > 0) {
        seq_printf(m, "Control Candidates\n");
        seq_printf(m, "------------------\n");

        for (i = 0; i < candidate_count; i++) {
            seq_printf(m,
                       "PID %-6d (%s) : High memory usage\n",
                       candidate_pids[i],
                       candidate_names[i]);
        }
        seq_printf(m, "\n");
    }

    /* ---- Memory Management Response ---- */
    seq_printf(m, "Memory Management Response\n");
    seq_printf(m, "--------------------------\n");

    if (mem_state == 2) {
        seq_printf(m, "Decision         : REDUCE MULTIPROGRAMMING\n");
        seq_printf(m, "Recommendation   : Suspend or limit memory-heavy processes\n");
    }
    else if (mem_state == 1) {
        seq_printf(m, "Decision         : MONITOR SYSTEM\n");
        seq_printf(m, "Recommendation   : Observe memory and process growth\n");
    }
    else {
        seq_printf(m, "Decision         : NO ACTION REQUIRED\n");
    }

    return 0;
}

/* ===============================
   /proc open
   =============================== */
static int mem_engine_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, mem_engine_proc_show, NULL);
}

/* ===============================
   /proc operations
   =============================== */
static const struct proc_ops mem_engine_proc_ops = {
    .proc_open    = mem_engine_proc_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

/* ===============================
   Module init / exit
   =============================== */
void mem_engine_proc_init(void)
{
    proc_create(PROC_NAME, 0, NULL, &mem_engine_proc_ops);
}

void mem_engine_proc_exit(void)
{
    remove_proc_entry(PROC_NAME, NULL);
}
