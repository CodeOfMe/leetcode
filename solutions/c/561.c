// 561. Array Partition I
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

// 排序后每对取较小者求和：即取排序后偶数下标元素之和
int arrayPairSum(int* nums, int numsSize) {
    qsort(nums, numsSize, sizeof(int), cmpInt);
    int sum = 0;
    for (int i = 0; i < numsSize; i += 2) sum += nums[i];  // 每对中的较小者
    return sum;
}
