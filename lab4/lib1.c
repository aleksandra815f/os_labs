//метод прямоугльников + пузырьковая сортировка
#include "contracts.h"
#include <math.h>
#include <stddef.h>

#define MAX_INTEGRAL_STEPS 10000000ULL

float sin_integral(float a, float b, float e) {
    if (!isfinite(a) || !isfinite(b) || !isfinite(e) || e <= 0.0f) {
        return NAN;
    }
    if (a == b) {
        return 0.0f;
    }

    double left = (double)a;
    double right = (double)b;
    double step = (double)e;
    double sign = 1.0;

    if (left > right) {
        double temp = left;
        left = right;
        right = temp;
        sign = -1.0;
    }

    double length = right - left;
    double raw_steps = ceil(length / step);
    if (raw_steps > (double)MAX_INTEGRAL_STEPS) {
        return NAN;
    }

    size_t steps = (size_t)raw_steps;
    double actual_step = length / (double)steps;
    double total_area = 0.0;

    for (size_t i = 0; i < steps; ++i) {
        double x = left + (double)i * actual_step;
        total_area += sin(x) * actual_step;
    }

    return (float)(total_area * sign);
}

int *sort(int *array, size_t n) {
    if (array == NULL || n < 2) {
        return array;
    }

    for (size_t pass = 0; pass < n - 1; ++pass) {
        int swapped = 0;
        for (size_t i = 0; i < n - pass - 1; ++i) {
            if (array[i] > array[i + 1]) {
                int temp = array[i];
                array[i] = array[i + 1];
                array[i + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }

    return array;
}
