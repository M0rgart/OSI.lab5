#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef void (*set_method_fn)(int);
typedef float (*sin_integral_fn)(float, float, float);
typedef int (*prime_count_fn)(int, int);

static int current_method = 1;
static HMODULE integral_library;
static HMODULE primes_library;
static set_method_fn set_integral_method;
static sin_integral_fn integral;
static set_method_fn set_prime_method;
static prime_count_fn primes;

static void usage(const char *name) {
    fprintf(stderr, "Usage: %s\nCommands: 0, 1 A B e, 2 A B\n", name);
}

static int load_integral(void) {
    if (integral != NULL) return 1;

    HMODULE library = LoadLibraryA(".\\integral.dll");
    if (library == NULL) {
        fprintf(stderr, "Could not load integral.dll (Windows error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }

    FARPROC method_address = GetProcAddress(library, "SetIntegralMethod");
    FARPROC integral_address = GetProcAddress(library, "SinIntegral");
    if (method_address == NULL) {
        fprintf(stderr, "Function SetIntegralMethod not found in integral.dll.\n");
    } else if (integral_address == NULL) {
        fprintf(stderr, "Function SinIntegral not found in integral.dll.\n");
    }
    if (method_address == NULL || integral_address == NULL) {
        FreeLibrary(library);
        return 0;
    }

    memcpy(&set_integral_method, &method_address, sizeof(set_integral_method));
    memcpy(&integral, &integral_address, sizeof(integral));
    integral_library = library;
    set_integral_method(current_method);
    return 1;
}

static int load_primes(void) {
    if (primes != NULL) return 1;

    HMODULE library = LoadLibraryA(".\\primes.dll");
    if (library == NULL) {
        fprintf(stderr, "Could not load primes.dll (Windows error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }

    FARPROC method_address = GetProcAddress(library, "SetPrimeMethod");
    FARPROC primes_address = GetProcAddress(library, "PrimeCount");
    if (method_address == NULL) {
        fprintf(stderr, "Function SetPrimeMethod not found in primes.dll.\n");
    } else if (primes_address == NULL) {
        fprintf(stderr, "Function PrimeCount not found in primes.dll.\n");
    }
    if (method_address == NULL || primes_address == NULL) {
        FreeLibrary(library);
        return 0;
    }

    memcpy(&set_prime_method, &method_address, sizeof(set_prime_method));
    memcpy(&primes, &primes_address, sizeof(primes));
    primes_library = library;
    set_prime_method(current_method);
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 1) {
        usage(argv[0]);
        return 1;
    }

    char line[256];
    int status = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int command;
        char extra;
        if (sscanf(line, "%d", &command) != 1) {
            if (line[0] != '\n' && line[0] != '\0') {
                fprintf(stderr, "Invalid command.\n");
                status = 1;
            }
            continue;
        }

        if (command == 0) {
            if (sscanf(line, "%d %c", &command, &extra) != 1) {
                fprintf(stderr, "Invalid command.\n");
                status = 1;
                continue;
            }
            current_method = current_method == 1 ? 2 : 1;
            if (set_integral_method != NULL) set_integral_method(current_method);
            if (set_prime_method != NULL) set_prime_method(current_method);
            printf("Method: %d\n", current_method);
        } else if (command == 1) {
            float a, b, e;
            if (sscanf(line, "%d %f %f %f %c", &command, &a, &b, &e, &extra) != 4) {
                fprintf(stderr, "Invalid command. Use: 1 A B e\n");
                status = 1;
                continue;
            }
            if (!load_integral()) {
                status = 1;
                continue;
            }
            float result = integral(a, b, e);
            if (isnan(result)) {
                fprintf(stderr, "Invalid integral arguments.\n");
                status = 1;
                continue;
            }
            printf("Integral: %.8f\n", result);
        } else if (command == 2) {
            int a, b;
            if (sscanf(line, "%d %d %d %c", &command, &a, &b, &extra) != 3) {
                fprintf(stderr, "Invalid command. Use: 2 A B\n");
                status = 1;
                continue;
            }
            if (!load_primes()) {
                status = 1;
                continue;
            }
            int result = primes(a, b);
            if (result < 0) {
                fprintf(stderr, "Invalid interval or sieve interval is too large.\n");
                status = 1;
                continue;
            }
            printf("Prime count: %d\n", result);
        } else {
            fprintf(stderr, "Unknown command.\n");
            status = 1;
        }
    }

    if (integral_library != NULL) FreeLibrary(integral_library);
    if (primes_library != NULL) FreeLibrary(primes_library);
    return status;
}
