#ifndef KNAPSACK_DP_H
#define KNAPSACK_DP_H

/* 动态规划法求解 0-1 背包
 * weights:  物品重量数组
 * values:   物品价值数组
 * n:        物品数量
 * capacity: 背包容量
 * selected: 输出参数，selected[i]=1 表示选中物品 i；
 *           传入 NULL 则仅返回最优值不追踪选择（用于大规模测试）
 * 返回: 最大总价值
 *
 * 时间复杂度 O(n*capacity)，空间复杂度 O(capacity)（滚动数组优化）
 * 当 selected != NULL 时需要额外 O(n*capacity/32) 空间存储路径
 * 注意：n*capacity 过大会导致内存不足或运行时间过长
 */
double knapsack_dp(int weights[], double values[], int n, int capacity, int selected[]);

#endif
