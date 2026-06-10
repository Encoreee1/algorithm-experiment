#ifndef KNAPSACK_BRUTE_FORCE_H
#define KNAPSACK_BRUTE_FORCE_H

/* 蛮力法求解 0-1 背包（枚举所有子集）
 * 仅适用于小规模 n <= 30
 * 返回: 最大总价值
 * 时间复杂度 O(2^n)
 */
double knapsack_brute_force(int weights[], double values[], int n, int capacity, int selected[]);

#endif
