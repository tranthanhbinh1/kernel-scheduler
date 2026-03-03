#include "sched/progs-sched.h"
#include "sched/task.h"

static void prog_print(int argc, char **argv, int out_fd) {
(void)argc;
(void)argv;
  int n = 10;
  for (int i = 0; i < n; i++) {
    task_writef(out_fd, "[print] %d/%d\n", i+1, n);
    task_delay(1);
  }
}

static void prog_spin(int argc, char **argv, int out_fd) {
(void)argc;
(void)argv;
  int i = 0;
  while (i<10) { 
    task_writef(out_fd, "[spin] %d\n", i++);
    for (int j=0;j<1000000000;j++);
  }
}

prog_desc_t progs_sched_table[] = {
  {"print", prog_print, "print <n> : prints n times with a delay"},
  {"spin",  prog_spin,  "spin      : infinite loop with a delay"},
  {NULL, NULL, NULL}
};

void progs_sched_init() {
  progs_register_table(progs_sched_table);
}

