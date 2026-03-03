#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "sched/timer.h"
#include "sched/task.h"

static sigset_t sigset_alrm;

volatile unsigned long g_ticks = 0;

void timer_disable(void) { sigprocmask(SIG_BLOCK, &sigset_alrm, NULL); }
void timer_enable(void)  { sigprocmask(SIG_UNBLOCK, &sigset_alrm, NULL); }

static void on_alarm(int sig, siginfo_t *si, void *uctx_void) {
  (void)sig;
  (void)si;
  ucontext_t *uctx = (ucontext_t*)uctx_void;
  g_ticks++;  
//write(1,".\n",2);
  task_schedule(uctx);
}

void timer_init(void) {
  sigemptyset(&sigset_alrm);
  sigaddset(&sigset_alrm, SIGALRM);
  timer_disable();
  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));
  sa.sa_sigaction = on_alarm;
  timer_mask(&sa.sa_mask);
  sa.sa_flags = SA_RESTART | SA_SIGINFO;
  if (sigaction(SIGALRM, &sa, NULL) != 0) {
    perror("sigaction");
    exit(1);
  }
}

void timer_arm_quantum(void) {
  struct itimerval it;
  memset(&it, 0, sizeof(it));
  it.it_interval.tv_usec = 1000000 / HZ;
  it.it_value = it.it_interval;
  if (setitimer(ITIMER_REAL, &it, NULL) != 0) {
    perror("setitimer");
    exit(1);
  }
}

void timer_disarm_quantum(void) {
  struct itimerval it;
  memset(&it, 0, sizeof(it));
  if (setitimer(ITIMER_REAL, &it, NULL) != 0) {
    perror("setitimer");
    exit(1);
  }
}

void timer_unmask(sigset_t *set) {
  sigemptyset(set);
}
void timer_mask(sigset_t *set) {
  sigemptyset(set);
  sigaddset(set, SIGALRM);
}
