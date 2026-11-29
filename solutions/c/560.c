// 560. Subarray Sum Equals K
#include "common.h"

// 前缀和 + 哈希计数：统计 sm - k 出现过的次数即为满足条件的子数组数
// 用开放寻址线性探测哈希表模拟 Python 的字典
static long long key_hash(int k) { return (long long)(k + 1000000007) % 16384; }

int subarraySum(int* nums, int numsSize, int k) {
    int hk[16384], hv[16384];
    for (int i = 0; i < 16384; i++) { hk[i] = 0; hv[i] = -1; }  // hv=-1 表示空槽

    int res = 0;
    int sm = 0;  // 当前前缀和
    for (int i = 0; i < numsSize; i++) {
        // 记录当前前缀和 sm 的出现次数
        long long p = key_hash(sm);
        while (hv[p] != -1 && hk[p] != sm) p = (p + 1) % 16384;
        if (hv[p] == -1) { hk[p] = sm; hv[p] = 0; }
        hv[p]++;
        // 更新前缀和
        sm += nums[i];
        // 若 sm - k 存在，累加其出现次数
        long long q = key_hash(sm - k);
        while (hv[q] != -1) {
            if (hk[q] == sm - k) { res += hv[q]; break; }
            q = (q + 1) % 16384;
        }
    }
    return res;
}
