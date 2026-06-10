#include "dp.h"
#include <stdlib.h>
#include <string.h>

#define MAX_TRACK_SIZE (50000000LL) /* 50M ints ~= 200MB */

/* 一维 DP（滚动数组优化），空间 O(capacity)
 * selected==NULL 时仅返回最优值（无追踪，省内存）*/
double knapsack_dp(int weights[], double values[], int n, int capacity, int selected[]) {
    double *dp = (double*)calloc(capacity + 1, sizeof(double));
    if (!dp) return -1.0;

    int *track = NULL;
    int words = 0;
    int do_track = (selected != NULL);

    if (do_track) {
        long long track_size = (long long)(capacity + 1) * ((n + 31LL) / 32);
        if (track_size > MAX_TRACK_SIZE) do_track = 0;
    }

    if (do_track) {
        words = (n + 31) / 32;
        track = (int*)calloc((capacity + 1) * words, sizeof(int));
        if (!track) do_track = 0;
    }

    for (int i = 0; i < n; i++) {
        int wi = weights[i];
        double vi = values[i];
        for (int w = capacity; w >= wi; w--) {
            double new_val = dp[w - wi] + vi;
            if (new_val > dp[w]) {
                dp[w] = new_val;
                if (do_track) {
                    int *src = track + (w - wi) * words;
                    int *dst = track + w * words;
                    memcpy(dst, src, words * sizeof(int));
                    dst[i / 32] |= (1 << (i % 32));
                }
            }
        }
    }

    /* 找到最大价值对应的容量 */
    double best_val = 0.0;
    int best_w = 0;
    for (int w = 0; w <= capacity; w++) {
        if (dp[w] > best_val) {
            best_val = dp[w];
            best_w = w;
        }
    }

    if (do_track && selected) {
        int *best_track = track + best_w * words;
        for (int i = 0; i < n; i++) {
            selected[i] = (best_track[i / 32] >> (i % 32)) & 1;
        }
    }

    free(dp);
    if (track) free(track);
    return best_val;
}
