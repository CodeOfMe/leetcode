// 1. Two Sum
#include "common.h"

// 用开放寻址线性探测哈希表，忠实还原 Python 里哈希表 O(n) 的解法
static long long key_hash(int k) { return (long long)(k + 1000000007) % 8192; }

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int hk[8192], hv[8192];
    for (int i = 0; i < 8192; i++) { hk[i] = 0; hv[i] = -1; }
    for (int i = 0; i < numsSize; i++) {
        int need = target - nums[i];
        long long p = key_hash(need);
        while (hv[p] != -1) {
            if (hk[p] == need) { res[0] = hv[p]; res[1] = i; return res; }
            p = (p + 1) % 8192;
        }
        long long q = key_hash(nums[i]);
        while (hv[q] != -1) q = (q + 1) % 8192;
        hk[q] = nums[i]; hv[q] = i;
    }
    *returnSize = 0; return res;
}
