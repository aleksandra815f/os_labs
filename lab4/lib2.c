//метод трапеций + сортировка Хоара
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
        double x1 = left + (double)i * actual_step;
        double x2 = x1 + actual_step;
        total_area += 0.5 * (sin(x1) + sin(x2)) * actual_step;
    }

    return (float)(total_area * sign);
}

static void hoare_quicksort(int *array, size_t left_bound, size_t right_bound) {
    if (left_bound >= right_bound) {
        return;
    }

    int pivot = array[left_bound + (right_bound - left_bound) / 2];
    size_t left_cursor = left_bound;
    size_t right_cursor = right_bound;

    while (1) {
        while (array[left_cursor] < pivot) {
            left_cursor++;
        }
        while (array[right_cursor] > pivot) {
            right_cursor--;
        }
        if (left_cursor >= right_cursor) {
            break;
        }
        int temp = array[left_cursor];
        array[left_cursor] = array[right_cursor];
        array[right_cursor] = temp;
        left_cursor++;
        right_cursor--;
    }

    hoare_quicksort(array, left_bound, right_cursor);
    hoare_quicksort(array, right_cursor + 1, right_bound);
}

int *sort(int *array, size_t n) {
    if (array == NULL || n < 2) {
        return array;
    }

    hoare_quicksort(array, 0, n - 1);
    return array;
}

