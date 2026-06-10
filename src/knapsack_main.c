/**
 * 0-1 背包算法测试程序
 * 测试蛮力法、动态规划法、贪心法、回溯法在不同规模下的执行时间
 * 输出 CSV 数据文件供 Python 绘图使用
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "knapsack/dp.h"
#include "knapsack/brute_force.h"
#include "knapsack/greedy.h"
#include "knapsack/backtrack.h"

#ifdef _WIN32
#include <windows.h>

/* 获取高精度时间 (毫秒) */
static double get_time_ms() {
    static LARGE_INTEGER freq;
    static int init = 0;
    if (!init) { QueryPerformanceFrequency(&freq); init = 1; }
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)(counter.QuadPart * 1000.0 / freq.QuadPart);
}
#else
static double get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}
#endif

/* 生成随机背包数据 */
static void gen_knapsack_data(int *weights, double *values, int n) {
    for (int i = 0; i < n; i++) {
        weights[i] = rand() % 100 + 1;                        /* 1-100 */
        values[i] = (rand() % 99001 + 1000) / 100.0;          /* 10.00 - 1000.00 */
    }
}

/* DP 估算：n * capacity > 此值则跳过（约耗时 > 120s） */
#define DP_MAX_OPS 5000000000LL

/* 物品数测试规模 */
int item_counts[] = {
    1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000,
    20000, 40000, 80000, 160000, 320000
};
int num_counts = 15;

/* 背包容量 */
int capacities[] = {10000, 100000, 1000000};
int num_caps = 3;

int main() {
    srand((unsigned)time(NULL));

    FILE *csv = fopen("data/knapsack_results.csv", "w");
    if (!csv) {
        printf("错误: 无法创建 data/knapsack_results.csv\n");
        return 1;
    }
    fprintf(csv, "items,capacity,algorithm,time_ms,total_value,items_selected\n");

    printf("========== 0-1 背包算法测试 ==========\n");
    printf("DP 上限估算: n*capacity <= %.0f 亿次操作\n", DP_MAX_OPS / 1e8);

    for (int c = 0; c < num_caps; c++) {
        int cap = capacities[c];
        printf("\n========== 背包容量 = %d ==========\n", cap);
        printf("%-10s %-14s %-12s %-16s %-10s\n",
               "物品数", "算法", "时间(ms)", "总价值", "选中数");

        for (int s = 0; s < num_counts; s++) {
            int n = item_counts[s];
            printf("--- n=%d ---\n", n);

            int *weights = (int*)malloc(n * sizeof(int));
            double *values = (double*)malloc(n * sizeof(double));
            int *selected = (int*)calloc(n, sizeof(int));
            gen_knapsack_data(weights, values, n);

            double t_start, t_end, elapsed, total_val;
            int sel_count = 0;

            /* ---- DP ---- */
            {
                long long est_ops = (long long)n * cap;
                if (est_ops <= DP_MAX_OPS) {
                    /* 小规模保留追踪，大规模跳过追踪 */
                    int *track_ptr = (est_ops <= 100000000LL) ? selected : NULL;
                    memset(selected, 0, n * sizeof(int));
                    t_start = get_time_ms();
                    total_val = knapsack_dp(weights, values, n, cap, track_ptr);
                    t_end = get_time_ms();
                    elapsed = t_end - t_start;
                    if (track_ptr) {
                        sel_count = 0;
                        for (int i = 0; i < n; i++) if (selected[i]) sel_count++;
                    } else {
                        sel_count = -1; /* 未追踪 */
                    }
                    printf("  %-12s %-12.2f %-16.2f %-10d\n",
                           "DP", elapsed, total_val, sel_count);
                    fprintf(csv, "%d,%d,DP,%.2f,%.2f,%d\n",
                            n, cap, elapsed, total_val, sel_count);
                } else {
                    printf("  %-12s (跳过, n*capacity=%.1e 过大)\n", "DP", (double)est_ops);
                }
            }

            /* ---- 贪心法 ---- */
            memset(selected, 0, n * sizeof(int));
            t_start = get_time_ms();
            total_val = knapsack_greedy(weights, values, n, cap, selected);
            t_end = get_time_ms();
            elapsed = t_end - t_start;
            sel_count = 0;
            for (int i = 0; i < n; i++) if (selected[i]) sel_count++;
            printf("  %-12s %-12.2f %-16.2f %-10d\n",
                   "Greedy", elapsed, total_val, sel_count);
            fprintf(csv, "%d,%d,Greedy,%.2f,%.2f,%d\n",
                    n, cap, elapsed, total_val, sel_count);

            /* ---- 回溯法 (仅 <=5000) ---- */
            if (n <= 5000) {
                memset(selected, 0, n * sizeof(int));
                t_start = get_time_ms();
                total_val = knapsack_backtrack(weights, values, n, cap, selected);
                t_end = get_time_ms();
                elapsed = t_end - t_start;
                sel_count = 0;
                for (int i = 0; i < n; i++) if (selected[i]) sel_count++;
                printf("  %-12s %-12.2f %-16.2f %-10d\n",
                       "Backtrack", elapsed, total_val, sel_count);
                fprintf(csv, "%d,%d,Backtrack,%.2f,%.2f,%d\n",
                        n, cap, elapsed, total_val, sel_count);
            } else {
                printf("  %-12s (跳过, n=%d 过大)\n", "Backtrack", n);
            }

            /* ---- 蛮力法 (仅 n<=25，仅 cap=10000) ---- */
            if (n <= 25 && cap <= 10000) {
                memset(selected, 0, n * sizeof(int));
                t_start = get_time_ms();
                total_val = knapsack_brute_force(weights, values, n, cap, selected);
                t_end = get_time_ms();
                elapsed = t_end - t_start;
                sel_count = 0;
                for (int i = 0; i < n; i++) if (selected[i]) sel_count++;
                printf("  %-12s %-12.2f %-16.2f %-10d\n",
                       "BruteForce", elapsed, total_val, sel_count);
                fprintf(csv, "%d,%d,BruteForce,%.2f,%.2f,%d\n",
                        n, cap, elapsed, total_val, sel_count);
            }

            free(weights);
            free(values);
            free(selected);
        }
    }

    fclose(csv);
    printf("\n数据已保存到 data/knapsack_results.csv\n");

    return 0;
}
