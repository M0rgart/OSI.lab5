#include "integral.h"
#include "primes.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void usage(const char *name) {
    fprintf(stderr,
            "Usage:\n"
            "  %s 1 <A> <B> <e>  (integral of sin(x))\n"
            "  %s 2 <A> <B>      (prime count)\n",
            name, name);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    int function = atoi(argv[1]);
    if (function == 1 && argc == 5) {
        SetIntegralMethod(1);
        float a = strtof(argv[2], NULL);
        float b = strtof(argv[3], NULL);
        float e = strtof(argv[4], NULL);
        float result = SinIntegral(a, b, e);
        if (isnan(result)) {
            fprintf(stderr, "Invalid integral arguments.\n");
            return 1;
        }
        printf("Integral: %.8f\n", result);
        return 0;
    }

    if (function == 2 && argc == 4) {
        SetPrimeMethod(1);
        int result = PrimeCount(atoi(argv[2]), atoi(argv[3]));
        if (result < 0) {
            fprintf(stderr, "Invalid interval or sieve interval is too large.\n");
            return 1;
        }
        printf("Prime count: %d\n", result);
        return 0;
    }

    usage(argv[0]);
    return 1;
}
