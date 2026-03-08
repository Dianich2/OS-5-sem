#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<fcntl.h>
#include<sys/stat.h>
#include <time.h>
#include<sys/types.h>
#include<sys/sysmacros.h>
#include<dirent.h>
#include <sys/inotify.h>


#define BUF_LEN (10 * (sizeof(struct inotify_event) + 255))
#define TRUE 1

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printf("Error: you must set directory path\n");
    exit(EXIT_FAILURE);
  }

  char* dirPath = argv[1];
  DIR* dir = opendir(dirPath);

  struct dirent* dr;

  if (dir == NULL) {
    printf("Error: opendir exit with error\n");
    exit(EXIT_FAILURE);
  }

  while (TRUE) {
    dr = readdir(dir);
    if (dr == NULL) {
      break;
    }

    if (strcmp(dr->d_name, ".") == 0 || strcmp(dr->d_name, "..") == 0) {
      continue;
    }
    printf("%s: ", dr->d_name);
    switch (dr->d_type) {
    case DT_REG: printf("Regular file\n"); break;
    case DT_DIR: printf("Directory\n"); break;
    case DT_LNK: printf("Symbolic link\n"); break;
    case DT_FIFO: printf("FIFO\n"); break;
    case DT_SOCK: printf("Socket\n"); break;
    case DT_CHR: printf("Character device\n"); break;
    case DT_BLK: printf("Block device\n"); break;
    default: printf("Unknown type\n"); break;
    }
  }

  if (closedir(dir) == -1) {
    printf("Error: closedir exit with error\n");
    exit(EXIT_FAILURE);
  }

  int inotifyFd, wd;
  char buf[BUF_LEN] __attribute__((aligned(8)));
  ssize_t numRead;

  inotifyFd = inotify_init();
  if (inotifyFd == -1) {
    printf("Error: inotify_init exit with error\n");
    exit(EXIT_FAILURE);
  }

  wd = inotify_add_watch(inotifyFd, dirPath, IN_CREATE | IN_DELETE | IN_MODIFY | IN_MOVE);
  if (wd == -1) {
    printf("Error: inotify_add_watch exit with error\n");
    close(inotifyFd);
    exit(EXIT_FAILURE);
  }

  while (TRUE) {
    numRead = read(inotifyFd, buf, sizeof(buf));
    if (numRead == -1) {
      printf("Error: read exit with error\n");
      break;
    }

    for (char* p = buf; p < buf + numRead; ) {
      struct inotify_event* ev = (struct inotify_event*)p;
      if (ev->mask & IN_CREATE)        printf("IN_CREATE \n");
      if (ev->mask & IN_DELETE)        printf("IN_DELETE \n");
      if (ev->mask & IN_MODIFY)        printf("IN_MODIFY \n");
      if (ev->mask & IN_MOVED_FROM)    printf("IN_MOVED_FROM \n");
      if (ev->mask & IN_MOVED_TO)      printf("IN_MOVED_TO \n");

      if (ev->len) {
        printf("%s\n", ev->name);
      }

      if (ev->mask & IN_ISDIR) {
        printf("dir\n");
      }
      fflush(stdout);
      p += sizeof(struct inotify_event) + ev->len;
    }
  }

  inotify_rm_watch(inotifyFd, wd);
  close(inotifyFd);

  return 0;
}