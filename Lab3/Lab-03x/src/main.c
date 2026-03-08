#include<stdio.h>
#include<windows.h>
#include<tchar.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	int kol = -1;

	if (argc < 2) {
		char buf[50];
		if (GetEnvironmentVariableA("ITER_NUM", buf, sizeof(buf)) > 0) {
			kol = atoi(buf);
		}
	}
	else {
		kol = _ttoi(argv[1]);
	}

	if (kol < 0) {
		if (argc < 2 && GetEnvironmentVariableA("ITER_NUM", NULL, 0) == 0) {
			fprintf(stderr, "Ошибка: не задано количество итераций\n");
			ExitProcess(1);
		}
		fprintf(stderr, "Количество итераций должно быть положительным");
		ExitProcess(1);
	}

	printf("Количество итераций = %d\n", kol);

	for (int i = 0; i < kol; i++) {
		printf("Номер текущей итерации = %d\n", i + 1);
		printf("PID процесса = %d\n", GetCurrentProcessId());
		Sleep(500);
	}

	ExitProcess(0);
}