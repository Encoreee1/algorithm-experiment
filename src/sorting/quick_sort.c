#include "quick_sort.h"

static long long comp_count = 0;

/* 子问题规模记录 */
#define MAX_SUBPROBLEMS 10000
static size_t subproblem_sizes[MAX_SUBPROBLEMS];
static size_t subproblem_count = 0;

static void record_subproblem(size_t size) {
    if (subproblem_count < MAX_SUBPROBLEMS) {
        subproblem_sizes[subproblem_count] = size;
    }
    subproblem_count++; /* 持续计数即使溢出（给出正确总量）*/
}

/* 三数取中法选择 pivot：取 left, mid, right 的中位数 */
static int median_of_three(int arr[], int left, int right) {
    int mid = left + (right - left) / 2;

    if (arr[left] > arr[mid]) {
        int tmp = arr[left]; arr[left] = arr[mid]; arr[mid] = tmp;
    }
    if (arr[left] > arr[right]) {
        int tmp = arr[left]; arr[left] = arr[right]; arr[right] = tmp;
    }
    if (arr[mid] > arr[right]) {
        int tmp = arr[mid]; arr[mid] = arr[right]; arr[right] = tmp;
    }

    /* 将 pivot 放到 right-1 位置 */
    int tmp = arr[mid];
    arr[mid] = arr[right - 1];
    arr[right - 1] = tmp;
    return right - 1;
}

static int partition(int arr[], int left, int right) {
    /* 小数组直接用最右元素作为 pivot */
    if (right - left < 3) {
        int pivot = arr[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            comp_count++;
            if (arr[j] <= pivot) {
                i++;
                int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
            }
        }
        int tmp = arr[i + 1]; arr[i + 1] = arr[right]; arr[right] = tmp;
        return i + 1;
    }

    int pivot_idx = median_of_three(arr, left, right);
    int pivot = arr[pivot_idx];
    int i = left;
    int j = right - 1;

    while (1) {
        do { i++; comp_count++; } while (arr[i] < pivot);
        do { j--; comp_count++; } while (arr[j] > pivot);
        if (i >= j) break;
        int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
    }

    int tmp = arr[i]; arr[i] = arr[right - 1]; arr[right - 1] = tmp;
    return i;
}

static void quick_sort_recursive(int arr[], int left, int right) {
    if (left < right) {
        size_t size = right - left + 1;
        record_subproblem(size);

        int pivot = partition(arr, left, right);
        quick_sort_recursive(arr, left, pivot - 1);
        quick_sort_recursive(arr, pivot + 1, right);
    }
}

long long quick_sort(int arr[], size_t n) {
    comp_count = 0;
    subproblem_count = 0;
    if (n <= 1) return 0;
    quick_sort_recursive(arr, 0, (int)n - 1);
    return comp_count;
}

long long quick_get_comparisons(void) {
    return comp_count;
}

void quick_reset_counter(void) {
    comp_count = 0;
}

size_t* quick_get_subproblem_sizes(void) {
    return subproblem_sizes;
}

size_t quick_get_subproblem_count(void) {
    return subproblem_count;
}

void quick_clear_subproblems(void) {
    subproblem_count = 0;
}
