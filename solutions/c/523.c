// 523. Continuous Subarray Sum
#include "common.h"

// Python 风格的取模：结果符号与除数 k 一致（floor 取模）。
static int pymod(int a, int k) {
    int r = a % k;
    if (r != 0 && (r < 0) != (k < 0)) r += k;
    return r;
}

// 开放寻址哈希集合，存已见过的余数
#define MS 8192
static unsigned int ms_hash(int k) { return (unsigned int)((long long)k + 1000000007) % MS; }

bool checkSubarraySum(int* nums, int numsSize, int k) {
    // k 为 0：检查是否有两个相邻元素都为 0
    if (k == 0) {
        for (int i = 1; i < numsSize; i++)
            if (nums[i] == 0 && nums[i - 1] == 0) return true;
        return false;
    }

    int mkey[MS]; int mused[MS];
    for (int i = 0; i < MS; i++) mused[i] = 0;

    int sm = 0;
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        sm = pymod(sm + num, k);   // 更新累计和对 k 取模

        // 忠实还原 Python 条件：
        // (sm in mods and num) or (i and not nums[i-1]) or (not sm and i)
        int inMods = 0;
        {
            unsigned int p = ms_hash(sm);
            while (mused[p]) {
                if (mkey[p] == sm) { inMods = 1; break; }
                p = (p + 1) % MS;
            }
        }
        int cond = (inMods && num != 0)
                || (i >= 1 && nums[i - 1] == 0)
                || (sm == 0 && i >= 1);
        if (cond) return true;

        // 将当前余数加入集合
        unsigned int p = ms_hash(sm);
        while (mused[p]) {
            if (mkey[p] == sm) break;
            p = (p + 1) % MS;
        }
        mused[p] = 1; mkey[p] = sm;
    }
    return false;
}
