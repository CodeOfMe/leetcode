// 169. Majority Element
#include "common.h"

// 用开放寻址线性探测哈希表统计每个数字出现次数，返回出现次数最多的数字（对应 Python 的 dict + max）。
static long long key_hash(int k) { return (long long)(k + 1000000007) % 8192; }

int majorityElement(int* nums, int numsSize) {
    int hk[8192], hv[8192], hc[8192];
    for (int i = 0; i < 8192; i++) { hk[i] = 0; hv[i] = -1; hc[i] = 0; }
    int best = 0, bestCount = 0;
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        long long p = key_hash(num);
        while (hv[p] != -1 && hk[p] != num) p = (p + 1) % 8192;
        if (hv[p] == -1) { hk[p] = num; hv[p] = 1; hc[p] = 0; }
        hc[p] += 1;
        // 只在严格更大时更新，复现 Python max 取首个达到最大计数的键
        if (hc[p] > bestCount) { bestCount = hc[p]; best = num; }
    }
    return best;
}
