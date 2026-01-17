#include <linux/module.h>
#include <linux/kernel.h>
#include "engine.h"

static int __init mem_engine_init(void)
{
    mem_state = 0;
    update_mem_stats();
    mem_engine_proc_init();
    printk(KERN_INFO "mem_engine loaded\n");
    return 0;
}

static void __exit mem_engine_exit(void)
{
    mem_engine_proc_exit();
    printk(KERN_INFO "mem_engine unloaded\n");
}

module_init(mem_engine_init);
module_exit(mem_engine_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("OS Project");
MODULE_DESCRIPTION("Memory Pressure Engine");
