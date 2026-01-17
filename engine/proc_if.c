#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "engine.h"

#define PROC_NAME "mem_engine"

/* ---- Derived feature helpers (NO core logic change) ---- */
static int last_used_pct = -1;
static int stable_count = 0;

static int mem_engine_proc_show(struct seq_file *m, void *v)
{
    const char *trend;
    const char *prediction;
    const char *stability;

    /* Ensure stats are fresh when proc is read */
    update_mem_stats();

    /* Base output (UNCHANGED) */
    seq_printf(m, "Total RAM: %lu\n", mem_total);
    seq_printf(m, "Free RAM:  %lu\n", mem_free);
    seq_printf(m, "Used %%:    %lu\n", mem_used_pct);

    if (mem_state == 0)
        seq_printf(m, "State:     NORMAL\n");
    else if (mem_state == 1)
        seq_printf(m, "State:     PRESSURE\n");
    else
        seq_printf(m, "State:     THRASHING\n");

    seq_printf(m, "Action:    %s\n", action);

    /* -------- Feature 1: Memory Trend -------- */
    if (last_used_pct == -1)
        trend = "STABLE";
    else if (mem_used_pct > last_used_pct + 2)
        trend = "INCREASING FAST";
    else if (mem_used_pct > last_used_pct)
        trend = "INCREASING";
    else
        trend = "STABLE";

    /* -------- Feature 2: Stability Index -------- */
    if (!strcmp(trend, "STABLE"))
        stable_count++;
    else
        stable_count = 0;

    if (stable_count > 5)
        stability = "HIGH";
    else if (stable_count > 2)
        stability = "MEDIUM";
    else
        stability = "LOW";

    /* -------- Feature 3: Thrashing Prediction -------- */
    if (mem_state == 2)
        prediction = "THRASHING CONFIRMED";
    else if (mem_state == 1 && strcmp(trend, "STABLE") != 0)
        prediction = "THRASHING POSSIBLE";
    else
        prediction = "NO THRASHING RISK";

    /* Print derived features */
    seq_printf(m, "Trend:            %s\n", trend);
    seq_printf(m, "Prediction:       %s\n", prediction);
    seq_printf(m, "Stability Index:  %s\n", stability);

    /* Update history */
    last_used_pct = mem_used_pct;

    return 0;
}

static int mem_engine_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, mem_engine_proc_show, NULL);
}

static const struct proc_ops mem_engine_proc_ops = {
    .proc_open    = mem_engine_proc_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

void mem_engine_proc_init(void)
{
    proc_create(PROC_NAME, 0, NULL, &mem_engine_proc_ops);
}

void mem_engine_proc_exit(void)
{
    remove_proc_entry(PROC_NAME, NULL);
}
