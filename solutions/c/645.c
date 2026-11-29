// 645. Set Mismatch
#include "common.h"

// 统计出现次数：cnt[v]。出现 2 次的是重复值，1..n 中次数为 0 的是缺失值
int* findErrorNums(int* nums, int numsSize, int* returnSize) {
    int* cnt = (int*)calloc(numsSize + 1, sizeof(int));
    for (int i = 0; i < numsSize; i++) cnt[nums[i]]++;

    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    for (int i = 1; i <= numsSize; i++) {
        if (cnt[i] == 2) res[0] = i;   // 重复的数字
        if (cnt[i] == 0) res[1] = i;   // 缺失的数字
    }
    free(cnt);
    return res;
}
