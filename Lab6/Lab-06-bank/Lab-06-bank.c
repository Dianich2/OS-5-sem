#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

FILE* file;
int countOfProcesses;
int countOfResources;

int** C;
int** M;
int** R;
int* A;
int* E;

BOOL* isProcessCompleted;
int curCountOfCheckedProcesses = 0;
int countOfCompletedProcesses = 0;


void readMatrix(int countOfRows, int countOfColumns, int*** matrix) {
	for (int i = 0; i < countOfRows; i++) {
		for (int j = 0; j < countOfColumns; j++) {
			fscanf(file, "%d", &(*matrix)[i][j]);
		}
	}
}

void readMas(int countOfColumns, int** mas) {
	for (int i = 0; i < countOfColumns; i++) {
		fscanf(file, "%d", &(*mas)[i]);
	}
}

void printMas(int countOfColums, int* mas) {
	for (int i = 0; i < countOfColums; i++) {
		printf("%d ", mas[i]);
	}
	printf("\n\n");
}

void printMatrix(int countOfRows, int countOfColums, int** matrix) {
	for (int i = 0; i < countOfRows; i++) {
		for (int j = 0; j < countOfColums; j++) {
			printf("%d ", matrix[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

BOOL checkDataForCorrectness() {
	for (int i = 0; i < countOfResources; i++) {
		int sum = 0;
		for (int j = 0; j < countOfProcesses; j++) {
			sum += C[j][i];
		}
		if (sum + A[i] != E[i]) {
			return FALSE;
		}
	}
	return TRUE;
}

BOOL checkImplementability() {
	for (int i = 0; i < countOfProcesses; i++) {
		for (int j = 0; j < countOfResources; j++) {
			if (R[i][j] > E[j]) {
				return FALSE;
			}
		}
	}
	return TRUE;
}

void searchDeadlock() {
	while (TRUE) {
		for (int i = 0; i < countOfProcesses; i++) {
			BOOL t = TRUE;
			if (!isProcessCompleted[i]) {
				for (int j = 0; j < countOfResources; j++) {
					if (R[i][j] > A[j]) {
						t = FALSE;
						break;
					}
				}
				if (t) {
					printf("Process %d complete\n", i);
					for (int j = 0; j < countOfResources; j++) {
						A[j] += C[i][j];
					}
					isProcessCompleted[i] = TRUE;
					countOfCompletedProcesses++;
					curCountOfCheckedProcesses = 0;
				}
				else {
					curCountOfCheckedProcesses++;
				}
			}
			else {
				curCountOfCheckedProcesses++;
			}
			if (curCountOfCheckedProcesses >= countOfProcesses || countOfCompletedProcesses == countOfProcesses) {
				return;
			}
		}
	}
}


int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	srand(time(NULL));

	if (argc < 2) {
		printf("You must set file name\n");
		ExitProcess(-1);
	}

	file = fopen(argv[1], "r");
	if (file == NULL) {
		printf("Error: fopen exit with error!\n");
		ExitProcess(1);
	}

	fscanf(file, "%d", &countOfProcesses);
	fscanf(file, "%d", &countOfResources);

	C = (int**)calloc(countOfProcesses, sizeof(int*));
	R = (int**)calloc(countOfProcesses, sizeof(int*));
	M = (int**)calloc(countOfProcesses, sizeof(int*));
	for (int i = 0; i < countOfProcesses; i++) {
		C[i] = (int*)calloc(countOfResources, sizeof(int));
		R[i] = (int*)calloc(countOfResources, sizeof(int));
		M[i] = (int*)calloc(countOfResources, sizeof(int));
	}

	A = (int*)calloc(countOfProcesses, sizeof(int));
	E = (int*)calloc(countOfProcesses, sizeof(int));

	readMatrix(countOfProcesses, countOfResources, &C);
	readMatrix(countOfProcesses, countOfResources, &M);

	readMas(countOfResources, &A);
	readMas(countOfResources, &E);

	for (int i = 0; i < countOfProcesses; i++) {
		for (int j = 0; j < countOfResources; j++) {
			R[i][j] = M[i][j] - C[i][j];
		}
	}

	printMatrix(countOfProcesses, countOfResources, C);
	printMatrix(countOfProcesses, countOfResources, M);
	printMatrix(countOfProcesses, countOfResources, R);

	printMas(countOfResources, A);
	printMas(countOfResources, E);

	if (!checkDataForCorrectness()) {
		printf("Error: data not correct!\n");
		ExitProcess(1);
	}
	else {
		printf("Data correct!\n\n");
	}

	if (!checkImplementability()) {
		printf("Error: all processes could not be comleted!\n");
		ExitProcess(1);
	}

	isProcessCompleted = (BOOL*)calloc(countOfProcesses, sizeof(BOOL));

	printf("Try complete processes: \n");
	searchDeadlock();
	printf("\n");

	if (countOfCompletedProcesses != countOfProcesses) {
		printf("Deadlock found!\n");
		printf("Processes involved in deadlock: ");
		for (int i = 0; i < countOfProcesses; i++) {
			if (!isProcessCompleted[i]) {
				printf("%d ", i);
			}
		}
		printf("\n");
	}
	else {
		printf("Deadlock not found! Initial state safe\n");
	}

	ExitProcess(0);
}