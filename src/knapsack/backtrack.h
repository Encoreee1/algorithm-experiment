#ifndef KNAPSACK_BACKTRACK_H
#define KNAPSACK_BACKTRACK_H

/* 回溯法求解 0-1 背包（深度优先搜索 + 剪枝）
 * 返回: 最大总价值
 * 最坏时间复杂度 O(2^n)，但剪枝大幅减少搜索空间
 */
double knapsack_backtrack(int weights[], double values[], int n, int capacity, int selected[]);

#endif
