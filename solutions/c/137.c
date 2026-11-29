// 137. Single Number II
#include "common.h"

// 去重求和：(sum(set)*3 - sum(nums)) / 2。先排序去重得到 set 之和
int singleNumber(int* nums, int numsSize) {
    // 复制并排序，便于去重
    int* a = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    for (int i = 0; i < numsSize; i++) a[i] = nums[i];
    // 简单排序（插入排序足够，规模小）
    for (int i = 1; i < numsSize; i++) {
        int v = a[i], j = i - 1;
        while (j >= 0 && a[j] > v) { a[j + 1] = a[j]; j--; }
        a[j + 1] = v;
    }

    long long sumAll = 0, sumSet = 0;
    for (int i = 0; i < numsSize; i++) {
        sumAll += a[i];
        if (i == 0 || a[i] != a[i - 1]) sumSet += a[i];   // 去重求和
    }
    free(a);
    return (int)((sumSet * 3 - sumAll) / 2);
}
