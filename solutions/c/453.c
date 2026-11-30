// 453. Minimum Moves to Equal Array Elements
#include "common.h"

// 总和减去最小值的 n 倍即为解（用 long long 防溢出）
int minMoves(int* nums, int numsSize) {
    long long sum = 0;
    int mn = nums[0];
    for (int i = 0; i < numsSize; i++) {
        sum += nums[i];
        if (nums[i] < mn) mn = nums[i];
    }
    return (int)(sum - (long long)mn * numsSize);
}
