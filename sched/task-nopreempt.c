#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <stdarg.h>

#include "sched/task.h"
#include "common/list.h"
#include "common/util.h"
#include "sched/term.h"
#include "sched/timer.h"

#define STACK_SZ (64 * 1024)

static list_node_t *runq_head, *runq_tail;
static list_node_t *z_head, *z_tail;

static ucontext_t kernel_ctx;

static task_t *current;

static int next_tid;

static void task_trampoline(uintptr_t fn_ptr, uintptr_t task_ptr) {
  prog_fn fn = (prog_fn)fn_ptr;
  task_t *t = (task_t*)task_ptr;
  fn(t->argc, t->argv, t->out_fd);
  task_exit();
}

void task_init(void) {
  runq_head = runq_tail = NULL;
  z_head = z_tail = NULL;
  current = NULL;
  next_tid = 1;
  timer_init();
}

int task_spawn(char *name, prog_fn fn, int argc, char **argv) {
  task_t *t = (task_t*)calloc(1, sizeof(task_t));
  if (!t) { perror("calloc"); return -1; }

  t->tid = next_tid++;
  t->state = T_READY;
  t->stack_sz = STACK_SZ;
  t->stack = malloc(t->stack_sz);
  if (!t->stack) { perror("malloc"); free(t); return -1; }

  t->argc = argc;
  t->argv = (argc > 0 && argv) ? dup_argv(argc, argv) : NULL;

  snprintf(t->name, sizeof(t->name), "%s", name ? name : "task");

  open_task_log_and_xterm(t, t->name);
  
  getcontext(&t->ctx);
  timer_unmask(&t->ctx.uc_sigmask);
  t->ctx.uc_stack.ss_sp = t->stack;
  t->ctx.uc_stack.ss_size = t->stack_sz;
  t->ctx.uc_link = &kernel_ctx;

  makecontext(&t->ctx, (void(*)())task_trampoline, 2,
              (uintptr_t)fn, (uintptr_t)t);

  list_push(&runq_head, &runq_tail, (void*)t);
  return t->tid;
}

void task_schedule(ucontext_t *uctx) {(void)uctx;}

void task_yield(void) {
  // to be implemented
}

void task_exit(void) {
  // to be implemented
}

void task_run_until_idle(void) {
  timer_arm_quantum();
  timer_disable();
  while (1) {
    // to be implemented
  }
  timer_disarm_quantum();
}

void task_reap(void) {
  task_t *t;
  while ((t = (task_t*)list_pop(&z_head, &z_tail)) != NULL) {
    close_task_log_and_xterm(t);
    free_argv(t->argc, t->argv);
    free(t->stack);
    free(t);
  }
}

void task_delay(unsigned long seconds) {
  unsigned long end = g_ticks + seconds * HZ;
  while (g_ticks < end) {
    task_yield();
  }
}

void task_writef(int fd, char *fmt, ...) {
  va_list ap;
  timer_disable();
  va_start(ap, fmt);
  vdprintf(fd, fmt, ap);
  va_end(ap);
  timer_enable();
}
