// 217. Contains Duplicate
#include "common.h"

// 用开放寻址线性探测哈希表模拟 Python 的 dict 判重
#define HT 65536
static long long hk_hash(int k) { return ((long long)k + 1000000007LL) % HT; }

bool containsDuplicate(int* nums, int numsSize) {
    static int occ[HT];
    static int keys[HT];
    for (int i = 0; i < HT; i++) occ[i] = 0;
    for (int i = 0; i < numsSize; i++) {
        long long p = hk_hash(nums[i]);
        while (occ[p]) {
            if (keys[p] == nums[i]) return true; // 已存在即重复
            p = (p + 1) % HT;
        }
        occ[p] = 1; keys[p] = nums[i];
    }
    return false;
}
