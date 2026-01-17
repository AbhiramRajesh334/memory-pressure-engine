#ifndef ENGINE_H
#define ENGINE_H

/* Memory statistics (defined in mem_stats.c) */
extern unsigned long mem_total;
extern unsigned long mem_free;
extern unsigned long mem_used_pct;

/* Memory state */
extern int mem_state;          /* 0=NORMAL, 1=PRESSURE, 2=THRASHING */
extern const char *action;

/* Functions */
void update_mem_stats(void);
void mem_engine_proc_init(void);
void mem_engine_proc_exit(void);

#endif
