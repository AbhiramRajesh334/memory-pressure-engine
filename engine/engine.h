#ifndef ENGINE_H
#define ENGINE_H

/* ===============================
   Memory statistics (mem_stats.c)
   =============================== */
extern unsigned long mem_total;
extern unsigned long mem_free;
extern unsigned long mem_used_pct;

/* ===============================
   Memory state
   =============================== */
/* 0 = NORMAL, 1 = PRESSURE, 2 = THRASHING */
extern int mem_state;
extern const char *action;

/* ===============================
   Process load (multiprogramming)
   =============================== */
extern int total_processes;
extern int heavy_processes;
extern const char *load_state;   /* NORMAL / HIGH / OVERCOMMITTED */

/* ===============================
   Functions
   =============================== */
void update_mem_stats(void);
void update_process_load(void);

void mem_engine_proc_init(void);
void mem_engine_proc_exit(void);

#endif

