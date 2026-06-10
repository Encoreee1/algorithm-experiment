#ifndef QUICK_SORT_H
#define QUICK_SORT_H

#include <stddef.h>

/* 快速排序：不稳定排序，平均 O(n log n) 时间，O(log n) 栈空间
 * arr: 待排序数组
 * n:   数组长度
 * 返回：比较操作执行次数
 */
long long quick_sort(int arr[], size_t n);

/* 获取/重置比较计数器 */
long long quick_get_comparisons(void);
void quick_reset_counter(void);

/* 子问题规模记录 */
size_t* quick_get_subproblem_sizes(void);
size_t quick_get_subproblem_count(void);
void quick_clear_subproblems(void);

#endif
