#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <stddef.h>

/* 合并排序：稳定排序，O(n log n) 时间，O(n) 空间
 * arr: 待排序数组
 * n:   数组长度
 * 返回：比较操作执行次数
 */
long long merge_sort(int arr[], size_t n);

/* 获取/重置比较计数器 */
long long merge_get_comparisons(void);
void merge_reset_counter(void);

/* 子问题规模记录 */
size_t* merge_get_subproblem_sizes(void);
size_t merge_get_subproblem_count(void);
void merge_clear_subproblems(void);

#endif
