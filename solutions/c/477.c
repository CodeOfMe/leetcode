// 477. Total Hamming Distance
#include "common.h"

// 统计每个二进制位上 1 的个数 ones[i]，每个位贡献 ones[i]*(n-ones[i])
int totalHammingDistance(int* nums, int numsSize) {
    int ones[32] = {0};
    for (int i = 0; i < numsSize; i++) {
        unsigned int num = (unsigned int)nums[i];
        for (int b = 0; num > 0; b++) {
            if (num & 1u) ones[b] += 1;
            num >>= 1;
        }
    }
    int res = 0;
    for (int i = 0; i < 32; i++) res += ones[i] * (numsSize - ones[i]);
    return res;
}
