#include "primes.h"
#include <stdlib.h>

static int method = 1;

void SetPrimeMethod(int value) {
    if (value == 1 || value == 2) method = value;
}

static int is_prime(int number) {
    if (number < 2) return 0;
    for (int divisor = 2; divisor <= number / divisor; divisor++) {
        if (number % divisor == 0) return 0;
    }
    return 1;
}

static int count_by_trial_division(int a, int b) {
    int count = 0;
    for (long long number = (a < 2 ? 2 : a); number <= b; number++) {
        count += is_prime((int)number);
    }
    return count;
}

static int count_by_sieve(int a, int b) {
    long long first = (a < 2 ? 2 : a);
    long long length = (long long)b - first + 1;
    if (length <= 0) return 0;
    if (length > 10000000) return -1;

    unsigned char *prime = malloc((size_t)length);
    if (prime == NULL) return -1;
    for (long long i = 0; i < length; i++) prime[i] = 1;

    for (long long p = 2; p <= b / p; p++) {
        long long start = ((first + p - 1) / p) * p;
        if (start < p * p) start = p * p;
        for (long long number = start; number <= b; number += p) {
            prime[number - first] = 0;
        }
    }

    int count = 0;
    for (long long i = 0; i < length; i++) count += prime[i] != 0;
    free(prime);
    return count;
}

int PrimeCount(int a, int b) {
    if (a < 0 || b < a) return -1;
    if (method == 1) return count_by_trial_division(a, b);
    return count_by_sieve(a, b);
}
