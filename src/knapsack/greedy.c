#include "greedy.h"
#include <stdlib.h>

typedef struct {
    int index;
    int weight;
    double value;
    double ratio; /* value / weight */
} Item;

static int cmp_desc(const void *a, const void *b) {
    double diff = ((Item*)b)->ratio - ((Item*)a)->ratio;
    if (diff > 0) return 1;
    if (diff < 0) return -1;
    return 0;
}

double knapsack_greedy(int weights[], double values[], int n, int capacity, int selected[]) {
    Item *items = (Item*)malloc(n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        items[i].index = i;
        items[i].weight = weights[i];
        items[i].value = values[i];
        items[i].ratio = values[i] / weights[i];
    }

    /* 按价值/重量比降序排序 */
    qsort(items, n, sizeof(Item), cmp_desc);

    /* 初始化 selected */
    for (int i = 0; i < n; i++) selected[i] = 0;

    int remaining = capacity;
    double total_value = 0.0;

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remaining) {
            selected[items[i].index] = 1;
            remaining -= items[i].weight;
            total_value += items[i].value;
        }
    }

    free(items);
    return total_value;
}
