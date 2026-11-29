// 164. Maximum Gap
#include "common.h"

// 计算给定整数列表中最大差值（桶排序思想）
int maximumGap(int* nums, int numsSize) {
    if (numsSize < 2) return 0; // 少于两个元素无法计算差值

    int n = numsSize;
    int mn = nums[0], mx = nums[0];
    for (int i = 1; i < n; i++) {
        if (nums[i] < mn) mn = nums[i];
        if (nums[i] > mx) mx = nums[i];
    }

    // 桶大小，+1 处理极端情况（如所有数都相同）
    int bSize = (mx - mn) / n + 1;
    if (bSize < 1) bSize = 1;
    int bNum = (mx - mn) / bSize + 1;

    // 每个桶记录其中的最小值和最大值，空桶用哨兵标记
    int* blo = malloc(sizeof(int) * bNum);
    int* bhi = malloc(sizeof(int) * bNum);
    for (int i = 0; i < bNum; i++) { blo[i] = INT_MAX; bhi[i] = INT_MIN; }

    for (int i = 0; i < n; i++) {
        int num = nums[i];
        int ind = (num - mn) / bSize;
        if (num < blo[ind]) blo[ind] = num;
        if (num > bhi[ind]) bhi[ind] = num;
    }

    int gap = 0;
    for (int i = 1; i < bNum; i++) {
        // 空桶：与前一个桶合并（继承其最大最小值）
        if (blo[i] == INT_MAX && bhi[i] == INT_MIN) {
            blo[i] = blo[i - 1];
            bhi[i] = bhi[i - 1];
        }
        int d = blo[i] - bhi[i - 1];
        if (d > gap) gap = d;
    }
    free(blo);
    free(bhi);
    return gap;
}
