#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include "sched/term.h"

void open_task_log_and_xterm(task_t *t, char *title) {
  (void)title;
  mkdir("tasklogs", 0700);

  char path[128];
  snprintf(path, sizeof(path), "tasklogs/t%d.log", t->tid);

  int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
  if (fd < 0) { perror("open log"); }

  pid_t pid = fork();
  if (pid == 0) {
    char cwd[512];
    if (!getcwd(cwd, sizeof(cwd))) cwd[0] = '\0';
    char abspath[640];
    snprintf(abspath, sizeof(abspath), "%s/%s", cwd, path);
    char script[1024];
    snprintf(script, sizeof(script),
             "tell application \"Terminal\" to do script \"tail -f '%s'\"",
             abspath);
    execlp("osascript", "osascript", "-e", script, (char*)NULL);
    _exit(127);
  }

  t->term_pid = pid;
  t->out_fd = fd;
}

void close_task_log_and_xterm(task_t *t) {
  close(t->out_fd);
  kill(t->term_pid, SIGTERM);
}

