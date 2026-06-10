#include "merge_sort.h"
#include <stdlib.h>
#include <string.h>

static long long comp_count = 0;

/* 子问题规模记录（动态数组） */
#define MAX_SUBPROBLEMS 10000
static size_t subproblem_sizes[MAX_SUBPROBLEMS];
static size_t subproblem_count = 0;

static void record_subproblem(size_t size) {
    if (subproblem_count < MAX_SUBPROBLEMS) {
        subproblem_sizes[subproblem_count] = size;
    }
    subproblem_count++; /* 持续计数即使溢出（给出正确总量）*/
}

static void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    if (!L || !R) {
        free(L); free(R);
        return;
    }

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        comp_count++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

static void merge_sort_recursive(int arr[], int left, int right) {
    if (left < right) {
        size_t size = right - left + 1;
        record_subproblem(size);

        int mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid);
        merge_sort_recursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

long long merge_sort(int arr[], size_t n) {
    comp_count = 0;
    subproblem_count = 0;
    if (n <= 1) return 0;
    merge_sort_recursive(arr, 0, (int)n - 1);
    return comp_count;
}

long long merge_get_comparisons(void) {
    return comp_count;
}

void merge_reset_counter(void) {
    comp_count = 0;
}

size_t* merge_get_subproblem_sizes(void) {
    return subproblem_sizes;
}

size_t merge_get_subproblem_count(void) {
    return subproblem_count;
}

void merge_clear_subproblems(void) {
    subproblem_count = 0;
}
