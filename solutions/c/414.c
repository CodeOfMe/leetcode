// 414. Third Maximum Number
#include "common.h"

// Python 版用 list(set(nums)) 去重，但集合遍历顺序不可复现；注释里把 s 描述为
// 有序（末元素最大、倒数第三为第三大），故这里忠实实现为「去重 + 升序排序」。
static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int thirdMax(int* nums, int numsSize) {
    int* s = (int*)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; i++) s[i] = nums[i];
    qsort(s, numsSize, sizeof(int), cmp_int);
    // 原地去重，得到升序唯一数组
    int n = 0;
    for (int i = 0; i < numsSize; i++) {
        if (n == 0 || s[i] != s[n - 1]) s[n++] = s[i];
    }
    // 升序时 s[n-1] >= s[0]，Python 里的过滤分支不会触发，保留语义
    int res;
    if (n >= 3) res = s[n - 3];
    else res = s[n - 1];
    free(s);
    return res;
}
