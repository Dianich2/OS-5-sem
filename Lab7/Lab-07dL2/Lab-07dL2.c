#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sched.h>
#include <stddef.h>
#include <time.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdatomic.h>
#include <stdbool.h>


int main(int argc, char* argv[]) {
  char buf[512];

  sprintf(buf, "cmd.exe /c start wsl /mnt/c/OS/Lab7/Lab-07xL/build/Lab-07xL %s", "60");
  system(buf);

  sprintf(buf, "cmd.exe /c start wsl /mnt/c/OS/Lab7/Lab-07xL/build/Lab-07xL %s", "120");
  system(buf);

  return 0;
}