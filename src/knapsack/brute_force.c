#include "brute_force.h"

/* 枚举所有 2^n 子集 */
double knapsack_brute_force(int weights[], double values[], int n, int capacity, int selected[]) {
    double best_value = 0.0;
    long long total = 1LL << n;

    for (long long mask = 0; mask < total; mask++) {
        int total_weight = 0;
        double total_value = 0.0;

        for (int i = 0; i < n; i++) {
            if (mask & (1LL << i)) {
                total_weight += weights[i];
                total_value += values[i];
                if (total_weight > capacity) break;
            }
        }

        if (total_weight <= capacity && total_value > best_value) {
            best_value = total_value;
            for (int i = 0; i < n; i++) {
                selected[i] = (mask >> i) & 1;
            }
        }
    }

    return best_value;
}
