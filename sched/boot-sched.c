#include <stdio.h>
#include "sched/shell-sched.h"
#include "sched/progs-sched.h"
#include "sched/task.h"
#include "common/shell.h"

int main(void) {
  printf("edu-kernel boot for testing scheduler\n");
  shell_sched_init();
  progs_sched_init();
  task_init();
  shell_run();
  return 0;
}
