#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define COUNT_OF_PROCESSES 10
#define ELEMENT_SIZE_IN_BYTES 4
#define PAGE_SIZE_IN_ELEMS 64
#define RAM_SIZE_IN_ELEMS 1024
#define PAGING_FILE_SIZE_IN_ELEMS 2048

#define RAM_PAGE_COUNT 16
#define PAGING_FILE_PAGE_COUNT 32
#define MAX_VIRTUAL_PAGE_COUNT 100
#define MAX_BLOCK_COUNT 100

#define TIME_FOR_PROCESS_CYCLE_MS 1000
#define TIME_FOR_ACCESS_MEMORY_LOWER_MS 30
#define TIME_FOR_ACCESS_MEMORY_UPPER_MS 40
#define TIME_FOR_ACCESS_PAGING_LOWER_MS 300
#define TIME_FOR_ACCESS_PAGING_UPPER_MS 400

#define TIME_FOR_STATISTICS_MS 10000

#define ALLOC_FLAG 'a'
#define FREE_FLAG 'f'

typedef struct {
	BOOL isCurPageInRAM;
	int pageIndex;
	ULONGLONG lastTimeUse;
	BOOL isPageChange;
} PageTableEntry;

typedef PageTableEntry* PageTable;

typedef struct {
	int startAddress;
	int countOfPage;
} Block;

typedef Block* Blocks;

typedef struct {
	int processID;
	PageTable pt;
	int pageCount;
	Blocks receivedBlocks;
	int receivedBlockCount;
	ULONGLONG totalRunTime;
	ULONGLONG totalPagingTime;
	ULONGLONG countOfPageFault;
	BOOL isProcessRunning;
	HANDLE hproc;
} Process;

typedef Process** Processes;

typedef struct {
	int processID;
	int pageIndex;
} RelationProcessPage;

typedef RelationProcessPage* RelationsProcessPage;

enum ProcessActions {
	ALLOC_MEMORY,
	FREE_MEMORY,
	FINISH_WORK
};

ULONGLONG totalTime = 0;

int* masForRAM;
int* masForPaging;
BOOL* isCurPageUsingInRAM;
BOOL* isCurPageUsingInPagingFile;
ULONGLONG* timestampForLRU;
RelationsProcessPage relationsProcessPage;

HANDLE hmutex;

Processes allProcesses;

enum ProcessActions getRandomProcessAction() {
	int randomNum = 1 + rand() % (10);
	if (randomNum >= 1 && randomNum <= 5) {
		return ALLOC_MEMORY;
	}
	if (randomNum >= 6 && randomNum <= 9) {
		return FREE_MEMORY;
	}
	return FINISH_WORK;
}

int getRandomCountOfElems(char flag) {
	if (flag == ALLOC_FLAG) {
		return (PAGE_SIZE_IN_ELEMS + rand() % (PAGE_SIZE_IN_ELEMS + 1));
	}
	if (flag == FREE_FLAG) {
		return (32 + rand() % (33));
	}
	return 0;
}

int getNumPageForUnloadFromRAMByLRU() {
	ULONGLONG earliestTime = -1;
	int pageIndex = -1;

	for (int i = 0; i < RAM_PAGE_COUNT; i++) {
		if (isCurPageUsingInRAM[i]) {
			if (pageIndex == -1 || timestampForLRU[i] < earliestTime) {
				pageIndex = i;
				earliestTime = timestampForLRU[i];
			}
		}
	}
	return pageIndex;
}

int getNumFreePageInRAM() {
	for (int i = 0; i < RAM_PAGE_COUNT; i++) {
		if (isCurPageUsingInRAM[i] == FALSE) {
			return i;
		}
	}
	return -1;
}

void freePageInRAM(int indexForRAMPage) {
	isCurPageUsingInRAM[indexForRAMPage] = FALSE;
	timestampForLRU[indexForRAMPage] = 0;
	relationsProcessPage[indexForRAMPage].pageIndex = -1;
	relationsProcessPage[indexForRAMPage].processID = -1;
}

void loadIntoRAMFromPagingFile(int indexForPagingPage, int indexForRAMPage, int procID) {
	int sleepTime = TIME_FOR_ACCESS_PAGING_LOWER_MS + rand()
		% (TIME_FOR_ACCESS_PAGING_UPPER_MS - TIME_FOR_ACCESS_PAGING_LOWER_MS + 1);

	ReleaseMutex(hmutex);
	Sleep(sleepTime);
	WaitForSingleObject(hmutex, INFINITE);
	totalTime += sleepTime;
	allProcesses[procID]->totalPagingTime += sleepTime;

	int elemStartInRAM = indexForRAMPage * PAGE_SIZE_IN_ELEMS;
	int elemStartInPaging = indexForPagingPage * PAGE_SIZE_IN_ELEMS;

	memcpy(&masForRAM[elemStartInRAM],
		&masForPaging[elemStartInPaging],
		ELEMENT_SIZE_IN_BYTES * PAGE_SIZE_IN_ELEMS);

	isCurPageUsingInRAM[indexForRAMPage] = TRUE;
	//isCurPageUsingInPagingFile[indexForPagingPage] = FALSE;
}

int loadIntoPagingFileFromRAM(int indexForRAMPage, int procID) {
	int indexForPagingPage = -1;
	for (int i = 0; i < PAGING_FILE_PAGE_COUNT; i++) {
		if (isCurPageUsingInPagingFile[i] == FALSE) {
			indexForPagingPage = i;
			break;
		}
	}

	if (indexForPagingPage == -1) {
		return -1;
	}

	int sleepTime = TIME_FOR_ACCESS_PAGING_LOWER_MS + rand()
		% (TIME_FOR_ACCESS_PAGING_UPPER_MS - TIME_FOR_ACCESS_PAGING_LOWER_MS + 1);

	ReleaseMutex(hmutex);
	Sleep(sleepTime);
	WaitForSingleObject(hmutex, INFINITE);
	totalTime += sleepTime;
	allProcesses[procID]->totalPagingTime += sleepTime;

	int elemStartInRAM = indexForRAMPage * PAGE_SIZE_IN_ELEMS;
	int elemStartInPaging = indexForPagingPage * PAGE_SIZE_IN_ELEMS;

	memcpy(&masForPaging[elemStartInPaging],
		&masForRAM[elemStartInRAM],
		ELEMENT_SIZE_IN_BYTES * PAGE_SIZE_IN_ELEMS);

	isCurPageUsingInPagingFile[indexForPagingPage] = TRUE;
	return indexForPagingPage;
}

void allocMemory(int size, Process* proc) {
	if (proc->pageCount > MAX_VIRTUAL_PAGE_COUNT) {
		return;
	}

	int countPageForAlloc = size / PAGE_SIZE_IN_ELEMS +
		(size % PAGE_SIZE_IN_ELEMS > 0 ? 1 : 0);

	if (countPageForAlloc == 0) {
		return;
	}

	int countOfFreePagesTogether = 0;
	int firstPage = -1;

	for (int i = 0; i < proc->pageCount; i++) {
		if (proc->pt[i].pageIndex == -1) {
			countOfFreePagesTogether++;
		}
		else {
			countOfFreePagesTogether = 0;
		}

		if (countOfFreePagesTogether == countPageForAlloc) {
			firstPage = i + 1 - countPageForAlloc;
			break;
		}
	}

	if (firstPage == -1) {
		return;
	}

	int indexForPages = firstPage;
	for (int i = 0; i < countPageForAlloc; i++) {
		proc->pt[indexForPages].isCurPageInRAM = FALSE;
		proc->pt[indexForPages].isPageChange = FALSE;
		proc->pt[indexForPages].lastTimeUse = 0;
		proc->pt[indexForPages].pageIndex = -1;
		indexForPages++;
	}

	if (proc->receivedBlockCount < MAX_BLOCK_COUNT) {
		Block block;
		block.startAddress = firstPage;
		block.countOfPage = countPageForAlloc;
		proc->receivedBlocks[proc->receivedBlockCount] = block;
		proc->receivedBlockCount++;
	}
}

void freeMemory(Process* proc) {
	if (proc->receivedBlockCount == 0) {
		return;
	}

	int indexBlockForFree = rand() % proc->receivedBlockCount;
	Block blockForFree = proc->receivedBlocks[indexBlockForFree];

	for (int i = 0; i < blockForFree.countOfPage; i++) {
		PageTableEntry* pte = &(proc->pt[blockForFree.startAddress + i]);
		if (pte->isCurPageInRAM) {
			freePageInRAM(pte->pageIndex);
		}
		else if (pte->pageIndex != -1) {
			isCurPageUsingInPagingFile[pte->pageIndex] = FALSE;
		}

		pte->pageIndex = -1;
		pte->isCurPageInRAM = FALSE;
		pte->isPageChange = FALSE;
		pte->lastTimeUse = -1;
	}

	if (indexBlockForFree < proc->receivedBlockCount - 1) {
		proc->receivedBlocks[indexBlockForFree] = proc->receivedBlocks[proc->receivedBlockCount - 1];
	}
	proc->receivedBlockCount--;
}

void processMemoryAccess(int procID) {
	Process* curProc = allProcesses[procID];

	if (curProc->receivedBlockCount == 0) {
		return;
	}

	int indexForBlockForAccess = rand() % curProc->receivedBlockCount;
	Block blockForAccess = curProc->receivedBlocks[indexForBlockForAccess];

	int indexForPageForAccess = rand() % blockForAccess.countOfPage;
	int indexForPageForAcessInAllPage = blockForAccess.startAddress + indexForPageForAccess;

	PageTableEntry* pte = &curProc->pt[indexForPageForAcessInAllPage];

	int sleepTime = TIME_FOR_ACCESS_MEMORY_LOWER_MS + rand() %
		(TIME_FOR_ACCESS_MEMORY_UPPER_MS - TIME_FOR_ACCESS_MEMORY_LOWER_MS + 1);

	WaitForSingleObject(hmutex, INFINITE);
	if (pte->isCurPageInRAM) {
		WaitForSingleObject(hmutex, INFINITE);
		pte->lastTimeUse = totalTime;
		timestampForLRU[pte->pageIndex] = totalTime;

		if ((rand() % 100) < 45) {
			pte->isPageChange = TRUE;
		}

		ReleaseMutex(hmutex);
		Sleep(sleepTime);
		totalTime += sleepTime;
	}
	else {
		curProc->countOfPageFault++;

		int indexForFreePageInRAM = -1;
		indexForFreePageInRAM = getNumFreePageInRAM();

		if (indexForFreePageInRAM == -1) {
			int earliestUsePage = getNumPageForUnloadFromRAMByLRU();
			if (earliestUsePage != -1) {
				int procIDOfOwnerFindPage = relationsProcessPage[earliestUsePage].processID;
				int indexPage = relationsProcessPage[earliestUsePage].pageIndex;

				PageTableEntry* pteFind = &allProcesses[procIDOfOwnerFindPage]->pt[indexPage];
				if (pteFind->isPageChange) {
					int indexPaging = loadIntoPagingFileFromRAM(earliestUsePage, curProc->processID);
					pteFind->isCurPageInRAM = FALSE;
					pteFind->isPageChange = FALSE;
					pteFind->pageIndex = indexPaging;
				}
				else {
					pteFind->isCurPageInRAM = FALSE;
				}

				indexForFreePageInRAM = earliestUsePage;
				freePageInRAM(indexForFreePageInRAM);
			}
		}

		if (indexForFreePageInRAM != -1) {
			if (pte->pageIndex != -1) {
				loadIntoRAMFromPagingFile(pte->pageIndex, indexForFreePageInRAM, curProc->processID);
			}
			else {
				memset(&masForRAM[indexForFreePageInRAM * PAGE_SIZE_IN_ELEMS], 0, PAGE_SIZE_IN_ELEMS * ELEMENT_SIZE_IN_BYTES);
				ReleaseMutex(hmutex);
				Sleep(10);
				WaitForSingleObject(hmutex, INFINITE);
				totalTime += 10;
			}

			pte->isCurPageInRAM = TRUE;
			pte->pageIndex = indexForFreePageInRAM;
			pte->isPageChange = FALSE;
			pte->lastTimeUse = totalTime;

			isCurPageUsingInRAM[indexForFreePageInRAM] = TRUE;
			timestampForLRU[indexForFreePageInRAM] = totalTime;
			relationsProcessPage[indexForFreePageInRAM].processID = procID;
			relationsProcessPage[indexForFreePageInRAM].pageIndex = indexForPageForAcessInAllPage;

			if ((rand() % 100) < 45) {
				pte->isPageChange = TRUE;
			}
		}

		ReleaseMutex(hmutex);
		Sleep(sleepTime);
		totalTime += sleepTime;
	}
}



DWORD WINAPI runProcess(LPVOID parms) {
	int processID = *((int*)parms);
	LARGE_INTEGER freq, begin, curTime;
	ULONGLONG diffTime;
	QueryPerformanceFrequency(&freq);

	while (allProcesses[processID]->isProcessRunning) {
		QueryPerformanceCounter(&begin);
		WaitForSingleObject(hmutex, INFINITE);
		enum ProcessActions action = getRandomProcessAction();

		switch (action) {
		case ALLOC_MEMORY: {
			int size = getRandomCountOfElems(ALLOC_FLAG);
			allocMemory(size, allProcesses[processID]);
			break;
		}
		case FREE_MEMORY: {
			freeMemory(allProcesses[processID]);
			break;
		}
		case FINISH_WORK: {
			allProcesses[processID]->isProcessRunning = FALSE;
			break;
		}
		}
		ReleaseMutex(hmutex);

		if (!allProcesses[processID]->isProcessRunning) {
			break;
		}

		processMemoryAccess(processID);

		QueryPerformanceCounter(&curTime);
		diffTime = curTime.QuadPart - begin.QuadPart;
		diffTime *= 1000;
		diffTime /= freq.QuadPart;
		if (diffTime < TIME_FOR_PROCESS_CYCLE_MS) {
			allProcesses[processID]->totalRunTime += diffTime;
			Sleep(TIME_FOR_PROCESS_CYCLE_MS - diffTime);
		}
		else {
			allProcesses[processID]->totalRunTime += diffTime;
		}
	}

	WaitForSingleObject(hmutex, INFINITE);
	freeMemory(allProcesses[processID]);
	ReleaseMutex(hmutex);

	return 0;
}

DWORD WINAPI printStatisticsFunc(LPVOID parms) {
	while (TRUE) {
		Sleep(TIME_FOR_STATISTICS_MS);
		BOOL areAllProcessFinish = TRUE;

		for (int i = 0; i < COUNT_OF_PROCESSES; i++) {
			if (allProcesses[i]->isProcessRunning) {
				areAllProcessFinish = FALSE;
				break;
			}
		}

		int countOfUsePageInRAM = 0;
		for (int i = 0; i < RAM_PAGE_COUNT; i++) {
			if (isCurPageUsingInRAM[i]) {
				countOfUsePageInRAM++;
			}
		}

		int countOfUsePageInPagingFile = 0;
		for (int i = 0; i < PAGING_FILE_PAGE_COUNT; i++) {
			if (isCurPageUsingInPagingFile[i]) {
				countOfUsePageInPagingFile++;
			}
		}

		printf("%50s", "\n===== STATISTICS =====\n");
		printf("--------------------------------------------------------------\n");
		printf("|   %5s   | %15s | %7s | %8s | %7s |\n", "TYPE", "USED_PAGE_COUNT", "SIZE, B", "ALL_PAGE", "SIZE, B");
		printf("|------------------------------------------------------------|\n");
		printf("|  %6s  | %15d | %7d | %8d | %7d |\n",
			"RAM",
			countOfUsePageInRAM,
			countOfUsePageInRAM * RAM_SIZE_IN_ELEMS * ELEMENT_SIZE_IN_BYTES,
			RAM_PAGE_COUNT,
			RAM_PAGE_COUNT * RAM_SIZE_IN_ELEMS * ELEMENT_SIZE_IN_BYTES);
		printf("|------------------------------------------------------------|\n");
		printf("|  %6s   | %15d | %7d | %8d | %7d |\n",
			"PAGING",
			countOfUsePageInPagingFile,
			countOfUsePageInPagingFile * PAGING_FILE_SIZE_IN_ELEMS * ELEMENT_SIZE_IN_BYTES,
			PAGING_FILE_PAGE_COUNT,
			PAGING_FILE_PAGE_COUNT * PAGING_FILE_SIZE_IN_ELEMS * ELEMENT_SIZE_IN_BYTES);
		printf("--------------------------------------------------------------\n");

		ULONGLONG totalPageFaults = 0;

		for (int i = 0; i < COUNT_OF_PROCESSES; i++) {
			totalPageFaults += allProcesses[i]->countOfPageFault;
			if (allProcesses[i]->isProcessRunning) {
				printf("P%d: Blocks: %d, Page Faults: %llu, RunTime: %llu, PagingTime: %llu\n",
					allProcesses[i]->processID,
					allProcesses[i]->receivedBlockCount,
					allProcesses[i]->countOfPageFault,
					allProcesses[i]->totalRunTime,
					allProcesses[i]->totalPagingTime);
			}
		}

		printf("\nCount of Page Faults: %llu\n\n", totalPageFaults);

		if (areAllProcessFinish) {
			break;
		}
	}
	return 0;
}

void freeAllRes() {
	free(masForRAM);
	free(masForPaging);
	free(isCurPageUsingInRAM);
	free(isCurPageUsingInPagingFile);
	free(timestampForLRU);
	free(relationsProcessPage);


	for (int i = 0; i < COUNT_OF_PROCESSES; i++) {
		if (allProcesses[i] != NULL) {
			if (allProcesses[i]->hproc != NULL) {
				CloseHandle(allProcesses[i]->hproc);
			}
			if (allProcesses[i]->pt) {
				free(allProcesses[i]->pt);
			}
			if (allProcesses[i]->receivedBlocks) {
				free(allProcesses[i]->receivedBlocks);
			}
			free(allProcesses[i]);
		}
	}

	free(allProcesses);
	CloseHandle(hmutex);
}


int main(int argc, char* argv[]) {
	srand(time(NULL));

	masForRAM = (int*)calloc(RAM_SIZE_IN_ELEMS, sizeof(int));
	if (masForRAM == NULL) {
		printf("Error: calloc for masForRAM exit with error!\n");
		ExitProcess(-1);
	}
	masForPaging = (int*)calloc(PAGING_FILE_SIZE_IN_ELEMS, sizeof(int));
	if (masForPaging == NULL) {
		printf("Error: calloc for masForPaging exit with error!\n");
		ExitProcess(-1);
	}
	isCurPageUsingInRAM = (BOOL*)calloc(RAM_PAGE_COUNT, sizeof(BOOL));
	if (isCurPageUsingInRAM == NULL) {
		printf("Error: calloc for isCurPageUsingInRAM exit with error!\n");
		ExitProcess(-1);
	}
	isCurPageUsingInPagingFile = (BOOL*)calloc(PAGING_FILE_PAGE_COUNT, sizeof(BOOL));
	if (isCurPageUsingInPagingFile == NULL) {
		printf("Error: calloc for isCurPageUsingInPagingFile exit with error!\n");
		ExitProcess(-1);
	}
	timestampForLRU = (ULONGLONG*)calloc(RAM_PAGE_COUNT, sizeof(ULONGLONG));
	if (timestampForLRU == NULL) {
		printf("Error: calloc for timestampForLRU exit with error!\n");
		ExitProcess(-1);
	}
	relationsProcessPage = (RelationsProcessPage)calloc(RAM_PAGE_COUNT, sizeof(RelationProcessPage));
	if (relationsProcessPage == NULL) {
		printf("Error: calloc for relationsProcessPage exit with error!\n");
		ExitProcess(-1);
	}

	hmutex = CreateMutexA(
		NULL,
		FALSE,
		NULL
	);

	if (hmutex == NULL) {
		printf("Error: CreateMutex exit with error!\n");
		ExitProcess(-1);
	}

	for (int i = 0; i < RAM_PAGE_COUNT; i++) {
		relationsProcessPage[i].processID = -1;
		relationsProcessPage[i].pageIndex = -1;
	}

	allProcesses = (Processes)calloc(COUNT_OF_PROCESSES, sizeof(Process));
	if (allProcesses == NULL) {
		printf("Error: calloc for allProcesses exit with error!\n");
		freeAllRes();
		ExitProcess(-1);
	}
	for (int i = 0; i < COUNT_OF_PROCESSES; i++) {
		allProcesses[i] = (Process*)calloc(1, sizeof(Process));
		if (allProcesses[i] == NULL) {
			printf("Error: calloc for allProcesses[i] exit with error!\n");
			ExitProcess(-1);
		}
		allProcesses[i]->countOfPageFault = 0;
		allProcesses[i]->processID = i;
		allProcesses[i]->receivedBlockCount = 0;
		allProcesses[i]->pageCount = MAX_VIRTUAL_PAGE_COUNT;
		allProcesses[i]->totalRunTime = 0;
		allProcesses[i]->totalPagingTime = 0;
		allProcesses[i]->pt = (PageTable)calloc(MAX_VIRTUAL_PAGE_COUNT, sizeof(PageTableEntry));
		if (allProcesses[i]->pt == NULL) {
			printf("Error: calloc for allProcesses[i]->pt exit with error!\n");
			freeAllRes();
			ExitProcess(-1);
		}
		allProcesses[i]->receivedBlocks = (Blocks)calloc(MAX_BLOCK_COUNT, sizeof(Block));
		if (allProcesses[i]->receivedBlocks == NULL) {
			printf("Error: calloc for allProcesses[i]->receivedBlocks exit with error!\n");
			freeAllRes();
			ExitProcess(-1);
		}

		for (int j = 0; j < MAX_VIRTUAL_PAGE_COUNT; j++) {
			allProcesses[i]->pt[j].pageIndex = -1;
		}
		allProcesses[i]->isProcessRunning = TRUE;

		allProcesses[i]->hproc = CreateThread(
			NULL,
			0,
			runProcess,
			&allProcesses[i]->processID,
			0,
			NULL
		);
		if (allProcesses[i]->hproc == NULL) {
			printf("Error: CreateThread exit with error!\n");
			freeAllRes();
			ExitProcess(-1);
		}
	}

	HANDLE hStatisticsProc = CreateThread(
		NULL,
		0,
		printStatisticsFunc,
		NULL,
		0,
		NULL
	);

	if (hStatisticsProc == NULL) {
		printf("Error: CreateThread exit with error!\n");
		freeAllRes();
		ExitProcess(-1);
	}

	for (int i = 0; i < COUNT_OF_PROCESSES; i++) {
		WaitForSingleObject(allProcesses[i]->hproc, INFINITE);
	}

	WaitForSingleObject(hStatisticsProc, INFINITE);
	CloseHandle(hStatisticsProc);

	freeAllRes();

	ExitProcess(0);
}