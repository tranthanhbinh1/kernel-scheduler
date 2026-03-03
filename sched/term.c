#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <signal.h>
#include "sched/term.h"

void open_task_log_and_xterm(task_t *t, char *title) {
  mkdir("tasklogs", 0700);

  char path[128];
  snprintf(path, sizeof(path), "tasklogs/t%d.log", t->tid);

  int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
  if (fd < 0) { perror("open log"); }

  pid_t pid = fork();
  if (pid == 0) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "tail -f '%s'", path);
    execlp("xterm", "xterm",
           "-T", title ? title : "task",
           "-e", "sh", "-c", cmd,
           (char*)NULL);
    _exit(127);
  }

  t->term_pid = pid;
  t->out_fd = fd;
}

void close_task_log_and_xterm(task_t *t) {
  close(t->out_fd);
  kill(t->term_pid, SIGTERM);
}

