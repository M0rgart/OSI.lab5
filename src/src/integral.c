#include "integral.h"
#include <math.h>

static int method = 1;

void SetIntegralMethod(int value) {
    if (value == 1 || value == 2) method = value;
}

float SinIntegral(float A, float B, float e) {
    if (!isfinite(A) || !isfinite(B) || !isfinite(e) || e <= 0.0f || B < A) return NAN;
    if (A == B) return 0.0f;

    double step_count = ceil(fabs((double)B - A) / e);
    if (step_count < 1.0 || step_count > 100000000.0) return NAN;

    int steps = (int)step_count;
    double width = ((double)B - A) / steps;
    double sum = 0.0;

    if (method == 1) {
        for (int i = 0; i < steps; i++) {
            sum += sinf((float)(A + (i + 0.5) * width));
        }
    } else {
        sum = (sinf(A) + sinf(B)) / 2.0;
        for (int i = 1; i < steps; i++) {
            sum += sinf((float)(A + i * width));
        }
    }
    return (float)(sum * width);
}
