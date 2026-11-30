// 219. Contains Duplicate II
#include "common.h"

// 开放寻址记录每个数字最后出现位置，模拟 Python 的 dict
#define HT 65536
static long long nk_hash(int k) { return ((long long)k + 1000000007LL) % HT; }

bool containsNearbyDuplicate(int* nums, int numsSize, int k) {
    static int occ[HT];
    static int keys[HT], vals[HT];
    for (int i = 0; i < HT; i++) occ[i] = 0;
    for (int i = 0; i < numsSize; i++) {
        long long p = nk_hash(nums[i]);
        while (occ[p]) {
            if (keys[p] == nums[i]) {
                if (i - vals[p] <= k) return true;
                vals[p] = i; // 更新最新位置
                break;
            }
            p = (p + 1) % HT;
        }
        if (!occ[p]) { occ[p] = 1; keys[p] = nums[i]; vals[p] = i; }
    }
    return false;
}
