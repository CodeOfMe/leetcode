// 260. Single Number III
#include "common.h"

// 用开放寻址线性探测哈希表统计每个数字出现次数，忠实还原 Python 里 Counter 计数的解法。
#define CAP 131072
static long long key_hash(int k) { return (unsigned int)k % CAP; }

int* singleNumber(int* nums, int numsSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 0;
    static int hk[CAP];   // 键
    static int hv[CAP];   // 出现次数（-1 表示空槽）
    for (int i = 0; i < CAP; i++) hv[i] = -1;

    // 统计每个元素出现的频率
    for (int i = 0; i < numsSize; i++) {
        long long p = key_hash(nums[i]);
        while (hv[p] != -1 && hk[p] != nums[i]) p = (p + 1) % CAP;
        if (hv[p] == -1) { hk[p] = nums[i]; hv[p] = 1; }
        else hv[p]++;
    }

    // 按首次出现顺序收集出现一次的两个数字（与 Python Counter.items() 顺序一致）
    for (int i = 0; i < numsSize; i++) {
        long long p = key_hash(nums[i]);
        while (hv[p] != -1 && hk[p] != nums[i]) p = (p + 1) % CAP;
        if (hv[p] == 1) {
            res[(*returnSize)++] = nums[i];
            hv[p] = 0;   // 去重，避免同一数字被重复收集
        }
    }
    return res;
}
