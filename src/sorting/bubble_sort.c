#include "bubble_sort.h"

static long long comp_count = 0;

long long bubble_sort(int arr[], size_t n) {
    comp_count = 0;
    if (n <= 1) return 0;
    for (size_t i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (size_t j = 0; j < n - 1 - i; j++) {
            comp_count++;
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    return comp_count;
}

long long bubble_get_comparisons(void) {
    return comp_count;
}

void bubble_reset_counter(void) {
    comp_count = 0;
}
