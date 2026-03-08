#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <dbghelp.h>

void HeapInfo(HANDLE hheap) {
  if (hheap == NULL) {
    printf("Error: invalid heap handle\n");
    return;
  }

  PROCESS_HEAP_ENTRY entry;
  SIZE_T heapSize = 0;
  ZeroMemory(&entry, sizeof(entry));

  while (TRUE) {
    BOOL walkResult = FALSE;
    walkResult = HeapWalk(hheap, &entry);

    if (!walkResult) break;

    printf("Address: %-p | Size: %-8u | Type: ", entry.lpData, entry.cbData);

    if (entry.wFlags & PROCESS_HEAP_REGION) {
      printf("REGION\n");
    }
    else if (entry.wFlags & PROCESS_HEAP_ENTRY_BUSY) {
      heapSize += entry.cbData;
      printf("BUSY\n");
    }
    else if (entry.wFlags & PROCESS_HEAP_UNCOMMITTED_RANGE) {
      printf("UNCOMMITTED_RANGE\n");
    }
    else {
      printf("UNKNOWN (Flags: 0x%04X)\n", entry.wFlags);
    }
  }

  printf("Calculated heap size: %u bytes\n", heapSize);
}

int main(int argc, char* argv[]) {
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);

  int COUNT_OF_BLOCKS = 10;
  size_t BLOCK_SIZE = 512 * 1024;

  if (argc < 3) {
    COUNT_OF_BLOCKS = atoi(argv[1]);
  }
  else if (argc < 4) {
    COUNT_OF_BLOCKS = atoi(argv[1]);
    BLOCK_SIZE = atoi(argv[2]) * 1024;
  }

  HANDLE hheap = HeapCreate(
    0,
    1 * 1024 * 1024,
    8 * 1024 * 1024
  );

  if (hheap == NULL) {
    printf("Error: HeapCreate exit with error\n");
    ExitProcess(-1);
  }

  printf("After HeapCreate\n");
  HeapInfo(hheap);
  system("pause & cls");

  LPVOID* blocks = (LPVOID*)calloc(COUNT_OF_BLOCKS, sizeof(LPVOID));

  for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
    blocks[i] = HeapAlloc(
      hheap,
      HEAP_ZERO_MEMORY,
      (SIZE_T)BLOCK_SIZE);

    if (blocks[i] == NULL) {
      printf("Error: HeapAlloc exit with error %d \n", GetLastError());
      free(blocks);
      ExitProcess(-1);
    }

    printf("After HeapAlloc %d\n", i + 1);
    HeapInfo(hheap);
    system("pause & cls");
  }


  int numCount = BLOCK_SIZE / sizeof(int);

  for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
    int* curBlock = (int*)blocks[i];
    for (int j = 0; j < numCount; j++) {
      curBlock[j] = j;
    }
  }

  printf("After fill\n");
  HeapInfo(hheap);
  system("pause & cls");

  for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
    if (!HeapFree(hheap, 0, blocks[i])) {
      printf("Error: HeapFree exit with error\n");
      free(blocks);
      ExitProcess(-1);
    }
  }

  printf("After HeapFree\n");
  HeapInfo(hheap);
  system("pause & cls");

  if (!HeapDestroy(hheap)) {
    printf("Error: HeapDestroy exit with error\n");
    free(blocks);
    ExitProcess(-1);
  }
  hheap = NULL;

  printf("After HeapDestroy\n");
  HeapInfo(hheap);
  system("pause & cls");
  free(blocks);

  ExitProcess(0);
}