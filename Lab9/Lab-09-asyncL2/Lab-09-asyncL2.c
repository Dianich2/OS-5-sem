#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <aio.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <errno.h>

#define BLOCK_SIZE 1024 * 64
#define MAX_PATH 260
#define MAX_FILES 50 

#define READ_OP 0
#define WRITE_OP 1

typedef struct FILE_CONTEXT {
  struct aiocb cb;
  long long countOfCopiedBytes;
  long long fileSize;
  int opType;
  int hSourceFile;
  int hDestFile;
  void* buf;
  int finished;
} FILE_CONTEXT;

atomic_long allCopiedBytes = 0;
atomic_long allBytesToCopy = 0;
atomic_int countOfUsedFiles = 0;

void handler(FILE_CONTEXT* fileContext) {
  int error_status = aio_error(&fileContext->cb);
  if (error_status == EINPROGRESS) return;

  long long getB = aio_return(&fileContext->cb);
  if (getB <= 0 && fileContext->fileSize > 0) {
    fileContext->finished = 1;
    atomic_fetch_sub(&countOfUsedFiles, 1);
    return;
  }

  if (fileContext->opType == READ_OP) {
    fileContext->opType = WRITE_OP;
    fileContext->cb.aio_fildes = fileContext->hDestFile;
    fileContext->cb.aio_nbytes = getB;
    fileContext->cb.aio_lio_opcode = LIO_WRITE;

    if (aio_write(&fileContext->cb) == -1) {
      fileContext->finished = 1;
      atomic_fetch_sub(&countOfUsedFiles, 1);
    }
  }
  else {
    atomic_fetch_add(&allCopiedBytes, getB);
    fileContext->countOfCopiedBytes += getB;

    if (fileContext->countOfCopiedBytes >= fileContext->fileSize) {
      close(fileContext->hSourceFile);
      close(fileContext->hDestFile);
      munmap(fileContext->buf, BLOCK_SIZE);
      fileContext->finished = 1;
      atomic_fetch_sub(&countOfUsedFiles, 1);
    }
    else {
      fileContext->opType = READ_OP;
      fileContext->cb.aio_fildes = fileContext->hSourceFile;
      fileContext->cb.aio_offset = fileContext->countOfCopiedBytes;
      fileContext->cb.aio_lio_opcode = LIO_READ;

      long long ost = fileContext->fileSize - fileContext->countOfCopiedBytes;
      fileContext->cb.aio_nbytes = (ost > BLOCK_SIZE) ? BLOCK_SIZE : ost;

      if (aio_read(&fileContext->cb) == -1) {
        fileContext->finished = 1;
        atomic_fetch_sub(&countOfUsedFiles, 1);
      }
    }
  }
}

int main(int argc, char* argv[]) {
  if (argc < 3) {
    printf("Usage: %s <source_dir> <dest_dir>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  DIR* sourceDir = opendir(argv[1]);
  if (!sourceDir) exit(EXIT_FAILURE);

  struct dirent* dr;
  FILE_CONTEXT* fileContexts[MAX_FILES];
  struct aiocb* lio_list[MAX_FILES];
  int count = 0;

  while ((dr = readdir(sourceDir)) != NULL && count < MAX_FILES) {
    if (strcmp(dr->d_name, ".") == 0 || strcmp(dr->d_name, "..") == 0) continue;

    char sPath[MAX_PATH], dPath[MAX_PATH];
    snprintf(sPath, MAX_PATH, "%s/%s", argv[1], dr->d_name);
    snprintf(dPath, MAX_PATH, "%s/%s", argv[2], dr->d_name);

    int src = open(sPath, O_RDONLY);
    if (src == -1) continue;

    int dst = open(dPath, O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (dst == -1) { close(src); continue; }

    struct stat st;
    fstat(src, &st);

    FILE_CONTEXT* ctx = (FILE_CONTEXT*)calloc(1, sizeof(FILE_CONTEXT));
    ctx->hSourceFile = src;
    ctx->hDestFile = dst;
    ctx->fileSize = st.st_size;
    ctx->opType = READ_OP;
    ctx->buf = mmap(NULL, BLOCK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    ctx->cb.aio_fildes = src;
    ctx->cb.aio_buf = ctx->buf;
    ctx->cb.aio_offset = 0;
    ctx->cb.aio_nbytes = (st.st_size > BLOCK_SIZE) ? BLOCK_SIZE : st.st_size;
    ctx->cb.aio_lio_opcode = LIO_READ;

    atomic_fetch_add(&allBytesToCopy, st.st_size);
    atomic_fetch_add(&countOfUsedFiles, 1);

    fileContexts[count] = ctx;
    lio_list[count] = &ctx->cb;
    count++;
  }
  closedir(sourceDir);

  if (count > 0) {
    if (lio_listio(LIO_NOWAIT, lio_list, count, NULL) == -1) {
      printf("Error: lio_listio exit with error\n");
      exit(EXIT_FAILURE);
    }
  }

  while (atomic_load(&countOfUsedFiles) > 0) {
    for (int i = 0; i < count; i++) {
      if (fileContexts[i] && !fileContexts[i]->finished) {
        if (aio_error(&fileContexts[i]->cb) != EINPROGRESS) {
          handler(fileContexts[i]);
        }
      }
    }

    long total = atomic_load(&allBytesToCopy);
    if (total > 0) {
      long copied = atomic_load(&allCopiedBytes);
      double curPercent = (double)(copied * 100) / total;
      int countLoadSym = (int)(curPercent / 4);

      printf("Copying: [");
      for (int i = 0; i < countLoadSym; i++) {
        printf("=");
      }
      for (int i = 0; i < 25 - countLoadSym; i++) {
        printf(".");
      }
      printf("] %.2f\n", curPercent);
      system("clear");
    }
    usleep(50000);
  }
  return 0;
}