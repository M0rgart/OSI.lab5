#include "gcf.h"

static int method = 1;

void SetGcfMethod(int value) {
    if (value == 1 || value == 2) method = value;
}

static int gcf_euclid(int a, int b) {
    while (b != 0) {
        int remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

static int gcf_naive(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;

    int candidate = a < b ? a : b;
    while (candidate > 1) {
        if (a % candidate == 0 && b % candidate == 0) return candidate;
        candidate--;
    }
    return 1;
}

int GCF(int A, int B) {
    if (A < 0 || B < 0) return -1;
    if (method == 1) return gcf_euclid(A, B);
    return gcf_naive(A, B);
}
