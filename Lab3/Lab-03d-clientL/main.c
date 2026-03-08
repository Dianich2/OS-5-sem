#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int *primes_numbers = NULL;
int primes_numbers_counter = 0;

_Bool isPrime(int num) {
	if (num <= 1) {
		return 0;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return 0;
	}
	return 1;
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
	if (argc < 3) {
		perror("You must set lower bound and upper bound\n");
		return 1;
	}

	int lower = atoi(argv[1]);
	int upper = atoi(argv[2]);
	if (lower > upper) {
		perror("Lower bound must be less than upper bound\n");
		return 1;
	}

	primes_numbers = (int*)malloc(sizeof(int) * (upper - lower + 1));

	findPrimeNum(lower, upper);

	int out_pipe = STDOUT_FILENO;

	if (write(out_pipe, &primes_numbers_counter, sizeof(primes_numbers_counter)) == -1) {
		free(primes_numbers);
		perror("Write to pipe exit with error\n");
		return 1;
	}
	if (primes_numbers_counter > 0) {
		if (write(out_pipe, primes_numbers, primes_numbers_counter * sizeof(int)) == -1) {
			free(primes_numbers);
			perror("Write to pipe exit with error\n");
			return 1;
		}
	}
	free(primes_numbers);
	return 0;
}
