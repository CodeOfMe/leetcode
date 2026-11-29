// 581. Shortest Unsorted Continuous Subarray
#include "common.h"

static int cmp_int581(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int findUnsortedSubarray(int* nums, int numsSize) {
    // 对原数组排序得到目标数组
    int* arr = (int*)malloc(sizeof(int) * (size_t)numsSize);
    memcpy(arr, nums, sizeof(int) * (size_t)numsSize);
    qsort(arr, (size_t)numsSize, sizeof(int), cmp_int581);

    // 从前向后找到第一个不匹配的位置
    int i = numsSize - 1;
    for (i = 0; i < numsSize; i++) {
        if (arr[i] != nums[i]) break;
    }
    // 从后向前找到最后一个不匹配的位置
    int j = numsSize - 1;
    while (j >= 0) {
        if (arr[j] != nums[j]) break;
        j -= 1;
    }
    free(arr);

    // 计算未排序子数组的长度
    return i < j ? j - i + 1 : 0;
}
