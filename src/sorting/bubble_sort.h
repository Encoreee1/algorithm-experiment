#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

#include <stddef.h>

/* 冒泡排序：稳定排序，O(n^2) 时间，O(1) 空间
 * arr: 待排序数组
 * n:   数组长度
 * 返回：比较操作执行次数
 */
long long bubble_sort(int arr[], size_t n);

/* 获取/重置比较计数器 */
long long bubble_get_comparisons(void);
void bubble_reset_counter(void);

#endif
