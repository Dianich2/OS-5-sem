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
#include <sys/mman.h>
#include <errno.h>


#define COUNT_OF_BLOCKS 10

static void myWrite(const char* s) {
  size_t n = strlen(s);
  write(1, s, n);
}

static void myGetchar() {
  char buf[2];
  read(0, buf, 1);
}

int main(int argc, char* argv[]) {
  char buf[128];
  const size_t BLOCK_SIZE = 512 * 1024;
  void* initialBreak = sbrk(0);

  void* blocks = sbrk(BLOCK_SIZE * COUNT_OF_BLOCKS);

  snprintf(buf, sizeof(buf), "Start address blocks %p\n", blocks);
  myWrite(buf);
  myGetchar();

  int countNum = BLOCK_SIZE / sizeof(int);

  for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
    int* nums = (int*)((char*)blocks + i * BLOCK_SIZE);
    for (int j = 0; j < countNum; j++) {
      nums[j] = j;
    }
  }

  myWrite("Nums fill\n");
  myGetchar();

  brk(initialBreak);

  myWrite("Free memory\n");
  myGetchar();

  return 0;
}
