// 41. First Missing Positive
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int firstMissingPositive(int* nums, int numsSize) {
    // 排序后从小到大扫描，res 记录当前缺失的最小正整数
    int* s = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    for (int i = 0; i < numsSize; i++) s[i] = nums[i];
    qsort(s, numsSize, sizeof(int), cmp_int);
    int res = 1;
    for (int i = 0; i < numsSize; i++) {
        if (s[i] == res) res += 1;
    }
    free(s);
    return res;
}
