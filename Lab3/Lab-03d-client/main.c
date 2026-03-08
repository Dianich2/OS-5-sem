#include<windows.h>
#include<stdio.h>
#include<stdlib.h>

int primes_numbers[100000];
int primes_numbers_counter = 0;

BOOL isPrime(int num) {
	if (num <= 1) {
		return FALSE;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return FALSE;
	}
	return TRUE;
}

void findPrimeNum(int lower, int upper) {
	for (int i = lower; i <= upper; i++) {
		if (isPrime(i)) {
			primes_numbers[primes_numbers_counter] = i;
			primes_numbers_counter++;
		}
	}
}


int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc < 3) {
		printf("Вы должны указать нижнюю и верхнюю границы диапазона для поиска простых чисел\n");
		return 1;
	}

	int lower = atoi(argv[1]);
	int upper = atoi(argv[2]);

	if (lower > upper) {
		printf("Нижняя граница должна быть меньше, чем верхняя\n");
		ExitProcess(1);
	}

	findPrimeNum(lower, upper);

	HANDLE hWrPi = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dBw;
	if (!WriteFile(hWrPi, &primes_numbers_counter, sizeof(primes_numbers_counter), &dBw, NULL)) {
		printf("Ошибка записи в канал!\n");
		ExitProcess(1);
	}
	if (primes_numbers_counter != 0) {
		if (!WriteFile(hWrPi, &primes_numbers, primes_numbers_counter * sizeof(int), &dBw, NULL)) {
			printf("Ошибка записи в канал!\n");
			ExitProcess(1);
		}
	}

	ExitProcess(0);
}