#ifndef KNAPSACK_GREEDY_H
#define KNAPSACK_GREEDY_H

/* 贪心法求解 0-1 背包（按价值/重量比降序选择）
 * 注意：贪心法对 0-1 背包不保证最优解
 * 返回: 获得的总价值
 * 时间复杂度 O(n log n)
 */
double knapsack_greedy(int weights[], double values[], int n, int capacity, int selected[]);

#endif
