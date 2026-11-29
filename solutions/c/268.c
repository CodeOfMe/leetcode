// 268. Missing Number
#include "common.h"

// 等差数列求和减去实际求和，差值即缺失的数字
int missingNumber(int* nums, int numsSize) {
    long total_sum = (long)numsSize * (numsSize + 1) / 2;  // 0..n 的总和
    long actual_sum = 0;
    for (int i = 0; i < numsSize; i++) actual_sum += nums[i];
    return (int)(total_sum - actual_sum);
}
