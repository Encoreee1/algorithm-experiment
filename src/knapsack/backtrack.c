#include "backtrack.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_N 5000

static double best_val;
static int best_selection[MAX_N];
static int cur_selection[MAX_N];
static int cur_weight;
static double cur_value;

/* 计算剩余物品的贪心上界（用于剪枝）*/
static double bound(int weights[], double values[], int n, int capacity,
                    int idx, int cur_w, double cur_v) {
    if (cur_w >= capacity) return cur_v; /* 容量已满，上界即当前价值 */
    /* 用 fractional knapsack 贪心上界 */
    double bound_val = cur_v;
    int remaining = capacity - cur_w;

    for (int i = idx; i < n && remaining > 0; i++) {
        if (weights[i] <= remaining) {
            remaining -= weights[i];
            bound_val += values[i];
        } else {
            bound_val += values[i] * ((double)remaining / weights[i]);
            break;
        }
    }
    return bound_val;
}

/* 按价值密度排序的索引 */
static int *sorted_idx;
static int *sorted_w;
static double *sorted_v;

static void backtrack(int n, int capacity, int idx) {
    if (idx == n) {
        if (cur_value > best_val) {
            best_val = cur_value;
            for (int i = 0; i < n; i++) {
                best_selection[sorted_idx[i]] = cur_selection[i];
            }
        }
        return;
    }

    /* 剪枝：计算上界 */
    double upper = bound(sorted_w, sorted_v, n, capacity, idx, cur_weight, cur_value);
    if (upper <= best_val) return;

    /* 尝试选择当前物品 */
    if (cur_weight + sorted_w[idx] <= capacity) {
        cur_selection[idx] = 1;
        cur_weight += sorted_w[idx];
        cur_value += sorted_v[idx];
        backtrack(n, capacity, idx + 1);
        cur_weight -= sorted_w[idx];
        cur_value -= sorted_v[idx];
    }

    /* 尝试不选择当前物品 */
    cur_selection[idx] = 0;
    backtrack(n, capacity, idx + 1);
}

/* 按价值密度排序的物品结构 */
typedef struct {
    int idx, w;
    double v, ratio;
} BackItem;

static int cmp_back_desc(const void *a, const void *b) {
    double diff = ((BackItem*)b)->ratio - ((BackItem*)a)->ratio;
    return (diff > 0) ? 1 : ((diff < 0) ? -1 : 0);
}

double knapsack_backtrack(int weights[], double values[], int n, int capacity, int selected[]) {
    if (n > MAX_N) n = MAX_N;

    BackItem *items = (BackItem*)malloc(n * sizeof(BackItem));
    for (int i = 0; i < n; i++) {
        items[i].idx = i;
        items[i].w = weights[i];
        items[i].v = values[i];
        items[i].ratio = values[i] / weights[i];
    }
    qsort(items, n, sizeof(BackItem), cmp_back_desc);

    sorted_idx = (int*)malloc(n * sizeof(int));
    sorted_w = (int*)malloc(n * sizeof(int));
    sorted_v = (double*)malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) {
        sorted_idx[i] = items[i].idx;
        sorted_w[i] = items[i].w;
        sorted_v[i] = items[i].v;
    }

    best_val = 0.0;
    cur_weight = 0;
    cur_value = 0.0;
    memset(best_selection, 0, sizeof(int) * n);
    memset(cur_selection, 0, sizeof(int) * n);

    backtrack(n, capacity, 0);

    for (int i = 0; i < n; i++) {
        selected[i] = best_selection[i];
    }

    free(items);
    free(sorted_idx);
    free(sorted_w);
    free(sorted_v);
    return best_val;
}
