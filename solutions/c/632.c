// 632. Smallest Range Covering Elements from K Lists
#include "common.h"

// 忠实还原 Python 思路：反复在所有子数组"当前末尾元素"里找最大值与最小值，
// 记录最大值所在子数组下标，然后把这些子数组的末尾弹出；某个子数组空了就返回 [L,R]。
int* smallestRange(int** nums, int* numsSize, int* returnSize) {
    int k = *numsSize;
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int* sz = (int*)malloc(sizeof(int) * k); // 每个子数组当前逻辑长度（弹出即减小）
    for (int i = 0; i < k; i++) sz[i] = numsSize[i];

    int L = 0, R = 0, have = 0;
    while (1) {
        int mn = nums[0][sz[0] - 1], mx = mn;
        int* ind = (int*)malloc(sizeof(int) * k);
        int ic = 0; ind[ic++] = 0;
        for (int i = 1; i < k; i++) {
            int v = nums[i][sz[i] - 1];
            if (v > mx) { mx = v; ic = 0; ind[ic++] = i; }
            else if (v == mx) { ind[ic++] = i; }
            else if (v < mn) { mn = v; }
        }
        if (!have || mx - mn <= R - L) { L = mn; R = mx; have = 1; }
        for (int j = 0; j < ic; j++) {
            int idx = ind[j]; sz[idx]--;
            if (sz[idx] == 0) {
                res[0] = L; res[1] = R;
                free(ind); free(sz);
                return res;
            }
        }
        free(ind);
    }
}
