// 303. Range Sum Query - Immutable
#include "common.h"

// 前缀和：构造时原地累加 nums，sumRange 做差 O(1)。忠实还原 Python。
typedef struct {
    int* nums;
    int n;
} NumArray;

NumArray* numArrayCreate(int* nums, int numsSize) {
    NumArray* obj = (NumArray*)malloc(sizeof(NumArray));
    int* a = (int*)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; i++) a[i] = nums[i];
    for (int i = 1; i < numsSize; i++) a[i] += a[i - 1];
    obj->nums = a;
    obj->n = numsSize;
    return obj;
}

int numArraySumRange(NumArray* obj, int i, int j) {
    // i==0 时直接取前缀和 nums[j]，否则做差
    return i ? obj->nums[j] - obj->nums[i - 1] : obj->nums[j];
}

void numArrayFree(NumArray* obj) {
    free(obj->nums);
    free(obj);
}
