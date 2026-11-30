// 525. Contiguous Array
#include "common.h"

// 在只含 0 和 1 的数组里，找含相同数量 0 和 1 的最长连续子数组。
// 把 0 记为 -1、1 记为 +1，前缀和相同的两处之间 0/1 数量相等。
int findMaxLength(int* nums, int numsSize) {
    int n = numsSize;
    // ind 记录每个前缀和首次出现的下标；前缀和取值范围 [-n, n]，加 n 偏移后落在 [0, 2n]
    // 用 2n+1 个槽位，用 -2 表示未出现（合法下标最小为 -1）
    int* ind = (int*)malloc(sizeof(int) * (2 * n + 1));
    for (int i = 0; i < 2 * n + 1; i++) ind[i] = -2;
    ind[n + 0] = -1;   // 前缀和 0 首次出现在虚拟下标 -1

    int res = 0, sm = 0;
    for (int i = 0; i < n; i++) {
        sm += (nums[i] == 1) ? 1 : -1;   // 遇到 1 加 1，遇到 0 减 1

        if (ind[n + sm] != -2) {
            int len = i - ind[n + sm];
            if (len > res) res = len;
        } else {
            ind[n + sm] = i;   // 记录该前缀和首次出现的下标
        }
    }

    free(ind);
    return res;
}
