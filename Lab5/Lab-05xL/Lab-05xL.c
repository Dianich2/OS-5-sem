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

int main(int argc, char* argv[])
{
  pid_t processId = getpid();
  pid_t threadId = syscall(SYS_gettid);
  pthread_t threadId2 = pthread_self();
  int nice;
  unsigned int cpu, node;
  if ((nice = getpriority(PRIO_PROCESS, processId)) == -1) {
    printf("Error: getpriority exit with error!\n");
    exit(EXIT_FAILURE);
  }
  clock_t start, end;
  start = clock();
  for (int i = 0; i < 1000000; i++) {
    if ((i + 1) % 1000 == 0) {
      printf("Current iteration number: %d\n", i + 1);
      printf("Current process PID: %d\n", processId);
      printf("Current thread TID: %d\n", threadId);
      printf("Current thread pthread_self(): %ld\n", threadId2);
      printf("Nice: %d\n", nice);
      getcpu(&cpu, &node);
      printf("Number of processors for current thread: %d\n\n", cpu);
      usleep(200000);
    }
  }
  end = clock();
  printf("Time: %f seconds\n", ((float)end - start) / CLOCKS_PER_SEC);
  getchar();
  exit(EXIT_SUCCESS);
}