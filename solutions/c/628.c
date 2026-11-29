// 628. Maximum Product of Three Numbers
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    return (*(int*)a) - (*(int*)b);
}

int maximumProduct(int* nums, int numsSize) {
    // 对数字列表进行排序，以方便获取最大值和最小值
    qsort(nums, numsSize, sizeof(int), cmp_int);

    // 计算最后三个数的乘积 和 第一个数与前两个最小数的乘积 的最大值
    int a = nums[numsSize - 1] * nums[numsSize - 2] * nums[numsSize - 3];
    int b = nums[0] * nums[1] * nums[numsSize - 1];
    return a > b ? a : b;
}
