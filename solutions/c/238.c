// 238. Product of Array Except Self
#include "common.h"

// 先正向算前缀积存入结果，再反向乘上后缀积
int* productExceptSelf(int* nums, int numsSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    *returnSize = numsSize;

    int m = 1;
    for (int i = 0; i < numsSize; i++) {  // 计算前缀积
        res[i] = m;
        m *= nums[i];
    }
    m = 1;
    for (int i = numsSize - 1; i >= 0; i--) {  // 结果 = 前缀积 * 后缀积
        res[i] *= m;
        m *= nums[i];
    }
    return res;
}
