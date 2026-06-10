/**
 * 排序算法测试程序
 * 测试冒泡排序、合并排序、快速排序在不同输入规模下的比较次数
 * 输出 CSV 数据文件供 Python 绘图使用
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sorting/bubble_sort.h"
#include "sorting/merge_sort.h"
#include "sorting/quick_sort.h"

/* 复制数组 */
static int* copy_array(int src[], size_t n) {
    int *dst = (int*)malloc(n * sizeof(int));
    memcpy(dst, src, n * sizeof(int));
    return dst;
}

/* 生成随机数组 */
static int* gen_random_array(size_t n) {
    int *arr = (int*)malloc(n * sizeof(int));
    for (size_t i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
    return arr;
}

/* 测试规模 */
size_t test_sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
int num_sizes = 7;

int main() {
    srand((unsigned)time(NULL));

    /* ===== 第(1)部分：100个随机数，两次测试 ===== */
    printf("========== 第(1)部分: 100个随机数两次测试 ==========\n\n");

    for (int round = 1; round <= 2; round++) {
        printf("--- 第%d次 ---\n", round);
        int *data = gen_random_array(100);
        printf("前10个随机数: ");
        for (int i = 0; i < 10; i++) printf("%d ", data[i]);
        printf("...\n");

        int *arr;

        arr = copy_array(data, 100);
        long long b_cmp = bubble_sort(arr, 100);
        printf("冒泡排序   比较次数: %lld\n", b_cmp);
        free(arr);

        arr = copy_array(data, 100);
        long long m_cmp = merge_sort(arr, 100);
        printf("合并排序   比较次数: %lld\n", m_cmp);
        free(arr);

        arr = copy_array(data, 100);
        long long q_cmp = quick_sort(arr, 100);
        printf("快速排序   比较次数: %lld\n", q_cmp);
        free(arr);

        free(data);
        printf("\n");
    }

    /* ===== 第(2)部分：不同规模测试 ===== */
    printf("========== 第(2)部分: 不同规模比较次数 ==========\n\n");
    printf("%-10s %-18s %-18s %-18s\n", "规模", "冒泡排序", "合并排序", "快速排序");
    printf("--------------------------------------------------------------\n");

    /* 同时输出 CSV */
    FILE *csv = fopen("data/sorting_comparisons.csv", "w");
    if (!csv) {
        printf("错误: 无法创建 data/sorting_comparisons.csv\n");
        return 1;
    }
    fprintf(csv, "size,bubble_sort,merge_sort,quick_sort\n");

    for (int s = 0; s < num_sizes; s++) {
        size_t n = test_sizes[s];
        int *data = gen_random_array(n);
        long long b_cmp, m_cmp, q_cmp;

        if (n <= 100000) {
            int *arr = copy_array(data, n);
            b_cmp = bubble_sort(arr, n);
            free(arr);
        } else {
            b_cmp = -1; /* 规模太大，跳过 */
        }

        int *arr = copy_array(data, n);
        m_cmp = merge_sort(arr, n);
        free(arr);

        arr = copy_array(data, n);
        q_cmp = quick_sort(arr, n);
        free(arr);

        printf("%-10zu %-18lld %-18lld %-18lld\n", n, b_cmp, m_cmp, q_cmp);
        fprintf(csv, "%zu,%lld,%lld,%lld\n", n, b_cmp, m_cmp, q_cmp);

        free(data);
    }

    fclose(csv);
    printf("\n数据已保存到 data/sorting_comparisons.csv\n");

    /* ===== 第(3)部分：子问题规模记录 (合并排序和快速排序) ===== */
    printf("\n========== 第(3)部分: 递归子问题规模 ==========\n");

    size_t sub_test[] = {10, 100, 1000};
    for (int s = 0; s < 3; s++) {
        size_t n = sub_test[s];
        int *data = gen_random_array(n);

        printf("\n--- 规模 %zu ---\n", n);

        /* 合并排序子问题 */
        int *arr = copy_array(data, n);
        merge_clear_subproblems();
        merge_sort(arr, n);
        size_t m_cnt = merge_get_subproblem_count();
        size_t *m_sizes = merge_get_subproblem_sizes();
        printf("合并排序子问题数量: %zu, 规模序列: ", m_cnt);
        for (size_t i = 0; i < m_cnt && i < 50; i++) {
            printf("%zu ", m_sizes[i]);
        }
        if (m_cnt > 50) printf("... (共%zu个)", m_cnt);
        printf("\n");
        free(arr);

        /* 快速排序子问题 */
        arr = copy_array(data, n);
        quick_clear_subproblems();
        quick_sort(arr, n);
        size_t q_cnt = quick_get_subproblem_count();
        size_t *q_sizes = quick_get_subproblem_sizes();
        printf("快速排序子问题数量: %zu, 规模序列: ", q_cnt);
        for (size_t i = 0; i < q_cnt && i < 50; i++) {
            printf("%zu ", q_sizes[i]);
        }
        if (q_cnt > 50) printf("... (共%zu个)", q_cnt);
        printf("\n");
        free(arr);

        free(data);
    }

    /* 保存子问题规模 CSV */
    csv = fopen("data/sorting_subproblems.csv", "w");
    if (!csv) {
        printf("错误: 无法创建 data/sorting_subproblems.csv\n");
        return 1;
    }
    fprintf(csv, "algorithm,size,subproblem_size\n");

    for (int s = 0; s < 3; s++) {
        size_t n = sub_test[s];
        int *data = gen_random_array(n);
        int *arr;

        arr = copy_array(data, n);
        merge_clear_subproblems();
        merge_sort(arr, n);
        size_t m_cnt = merge_get_subproblem_count();
        size_t *m_sizes = merge_get_subproblem_sizes();
        for (size_t i = 0; i < m_cnt; i++) {
            fprintf(csv, "merge_sort,%zu,%zu\n", n, m_sizes[i]);
        }
        free(arr);

        arr = copy_array(data, n);
        quick_clear_subproblems();
        quick_sort(arr, n);
        size_t q_cnt = quick_get_subproblem_count();
        size_t *q_sizes = quick_get_subproblem_sizes();
        for (size_t i = 0; i < q_cnt; i++) {
            fprintf(csv, "quick_sort,%zu,%zu\n", n, q_sizes[i]);
        }
        free(arr);

        free(data);
    }
    fclose(csv);
    printf("\n子问题数据已保存到 data/sorting_subproblems.csv\n");

    return 0;
}
