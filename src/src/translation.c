#include "translation.h"
#include <limits.h>
#include <stddef.h>

static int method = 1;

void SetTranslationMethod(int value) {
    if (value == 1 || value == 2) method = value;
}

char *translation(long x) {
    static char result[sizeof(unsigned long) * CHAR_BIT + 2];
    const unsigned int base = method == 1 ? 2u : 3u;
    unsigned long value = x < 0 ? 0UL - (unsigned long)x : (unsigned long)x;
    size_t length = 0;

    do {
        result[length++] = (char)('0' + value % base);
        value /= base;
    } while (value != 0);

    if (x < 0) result[length++] = '-';
    result[length] = '\0';

    for (size_t left = 0, right = length - 1; left < right; left++, right--) {
        char temporary = result[left];
        result[left] = result[right];
        result[right] = temporary;
    }
    return result;
}
