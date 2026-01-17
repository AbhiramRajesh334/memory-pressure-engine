#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "engine.h"

#define PROC_NAME "mem_engine"

static int mem_engine_proc_show(struct seq_file *m, void *v)
{
    /* Ensure stats are fresh when proc is read */
    update_mem_stats();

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
