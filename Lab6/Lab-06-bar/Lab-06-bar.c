#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MIN_VALUE -2000
#define MAX_VALUE 2000

int countOfThread = 0;
int countOfMatrix = 0;
int matrixSize = 0;

long*** matrices;
long** volatile resultMatrix;
long*** bufmatricesForThreads;

HANDLE* hThreads;

SYNCHRONIZATION_BARRIER syncBarrier;

DWORD WINAPI SumMatrixFunc(LPVOID parm) {
	int* parms = (int*)parm;
	int lower = *(parms);
	int upper = *(parms + 1);
	int index = *(parms + 2);

	for (int i = lower; i <= upper; i++) {
		for (int j = 0; j < matrixSize; j++) {
			for (int k = 0; k < matrixSize; k++) {
				bufmatricesForThreads[index][j][k] += matrices[i][j][k];
			}
		}
	}

	EnterSynchronizationBarrier(&syncBarrier, 0);
	for (int i = 0; i < matrixSize; i++) {
		for (int j = 0; j < matrixSize; j++) {
			InterlockedAdd(&resultMatrix[i][j], bufmatricesForThreads[index][i][j]);
		}
	}
	return 0;
}

void createMatrices() {
	matrices = (long***)calloc(countOfMatrix, sizeof(long**));
	for (int i = 0; i < countOfMatrix; i++) {
		matrices[i] = (long**)calloc(matrixSize, sizeof(long*));
		for (int j = 0; j < matrixSize; j++) {
			matrices[i][j] = (long*)calloc(matrixSize, sizeof(long));
		}
	}

	bufmatricesForThreads = (long***)calloc(countOfThread, sizeof(long**));
	for (int i = 0; i < countOfThread; i++) {
		bufmatricesForThreads[i] = (long**)calloc(matrixSize, sizeof(long*));
		for (int j = 0; j < matrixSize; j++) {
			bufmatricesForThreads[i][j] = (long*)calloc(matrixSize, sizeof(long));
		}
	}

	resultMatrix = (long**)calloc(matrixSize, sizeof(long*));
	for (int i = 0; i < matrixSize; i++) {
		resultMatrix[i] = (long*)calloc(matrixSize, sizeof(long));
	}

	hThreads = (HANDLE*)calloc(countOfThread, sizeof(HANDLE));

	InitializeSynchronizationBarrier(&syncBarrier, countOfThread, 0);
}

void FillMatrices() {
	for (int i = 0; i < countOfMatrix; i++) {
		for (int j = 0; j < matrixSize; j++) {
			for (int k = 0; k < matrixSize; k++) {
				matrices[i][j][k] = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
			}
		}
	}
}

void printMatrix(int sizeMatrix, long** matrix) {
	for (int i = 0; i < sizeMatrix; i++) {
		for (int j = 0; j < sizeMatrix; j++) {
			printf("%3d ", matrix[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

void FreeMemory() {
	for (int i = 0; i < countOfMatrix; i++) {
		for (int j = 0; j < matrixSize; j++) {
			free(matrices[i][j]);
		}
		free(matrices[i]);
	}
	free(matrices);

	for (int i = 0; i < countOfThread; i++) {
		for (int j = 0; j < matrixSize; j++) {
			free(bufmatricesForThreads[i][j]);
		}
		free(bufmatricesForThreads[i]);
	}
	free(bufmatricesForThreads);

	for (int j = 0; j < matrixSize; j++) {
		free(resultMatrix[j]);
	}
	free(resultMatrix);

	free(hThreads);

	DeleteSynchronizationBarrier(&syncBarrier);
}

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	srand(time(NULL));

	if (argc < 4) {
		printf("You must set count of threads, count of matrix, matrix size\n");
		ExitProcess(-1);
	}

	countOfThread = atoi(argv[1]);
	countOfMatrix = atoi(argv[2]);
	matrixSize = atoi(argv[3]);


	if (countOfThread <= 0) {
		printf("Error: count of thread must be positive\n");
		ExitProcess(-1);
	}

	if (countOfMatrix <= 0) {
		printf("Error: count of matrix must be positive\n");
		ExitProcess(-1);
	}

	if (matrixSize <= 0) {
		printf("Error: matrix size must be positive\n");
		ExitProcess(-1);
	}

	if ((countOfMatrix + 1) / 2 < countOfThread) {
		countOfThread = (countOfMatrix + 1) / 2;
	}

	printf("Count of threads = %d\n\n", countOfThread);

	createMatrices();
	FillMatrices();

	for (int i = 0; i < countOfMatrix; i++) {
		printMatrix(matrixSize, matrices[i]);
	}

	int perThread = countOfMatrix / countOfThread;
	int ost = countOfMatrix % countOfThread;

	for (int i = 0; i < countOfThread; i++) {
		int cur_lower = i * perThread + (i < ost ? i : ost);
		int cur_upper = cur_lower + perThread - 1 + (i < ost ? 1 : 0);

		//printf("%d %d\n", cur_lower, cur_upper);

		int* parms = (int*)calloc(3, sizeof(int));
		parms[0] = cur_lower;
		parms[1] = cur_upper;
		parms[2] = i;

		hThreads[i] = CreateThread(
			NULL,
			0,
			SumMatrixFunc,
			parms,
			0,
			NULL
		);

		if (hThreads[i] == NULL) {
			printf("Error: CreateThread exit with error\n");
			ExitProcess(-1);
		}
	}

	WaitForMultipleObjects(countOfThread, hThreads, TRUE, INFINITE);

	printf("--- Result matrix ---\n");
	printMatrix(matrixSize, resultMatrix);
	FreeMemory();

	ExitProcess(0);
}