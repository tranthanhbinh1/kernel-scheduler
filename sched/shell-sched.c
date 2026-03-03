#include <stdio.h>
#include "sched/shell-sched.h"
#include "common/shell.h"
#include "common/progs.h"
#include "sched/task.h"

extern cmd_t cmds_sched_table[];

static int cmd_help(int argc, char **argv) {
  (void)argc; (void)argv;
  puts("commands:");
  for (int i = 0; cmds_sched_table[i].name; i++) puts(cmds_sched_table[i].help);
  return 0;
}

static int cmd_progs(int argc, char **argv) {
  (void)argc; (void)argv;
  puts("available programs:");
  progs_print();
  return 0;
}

static int cmd_run(int argc, char **argv) {
  if (argc < 2) {
    puts("usage: run <prog> [args...]");
    return -1;
  }

  char *pname = argv[1];
  prog_desc_t *p = progs_find(pname);
  if (!p) {
    printf("unknown program: %s\n", pname);
    return -1;
  }

  int pargc = argc - 1;
  char **pargv = &argv[1];

  int tid = task_spawn(pname, p->fn, pargc, pargv);
  if (tid < 0) {
    puts("spawn failed");
    return -1;
  }
  printf("spawned tid=%d (%s)\n", tid, pname);
  return 0;
}

static int cmd_go(int argc, char **argv) {
  (void)argc; (void)argv;
  puts("running...");
  task_run_until_idle();
  puts("done (idle).");
  return 0;
}

static int cmd_exit(int argc, char **argv) {
  (void)argc; (void)argv;
  return 1;
}

static int cmd_reap(int argc, char **argv) {
  (void)argc; (void)argv;
  task_reap();
  puts("reaped.");
  return 0;
}

cmd_t cmds_sched_table[] = {
  {"help",  cmd_help, "help                  : show this help"},
  {"progs", cmd_progs,"progs                 : list available programs"},
  {"run",   cmd_run,  "run <prog> [args...]  : spawn a task"},
  {"go",    cmd_go,   "go                    : run scheduler until idle"},
  {"reap",  cmd_reap, "reap                  : free zombies"},
  {"exit",  cmd_exit, "exit                  : quit"},
  {NULL, NULL, NULL}
};

void shell_sched_init() {
  shell_register_table(cmds_sched_table);
}


