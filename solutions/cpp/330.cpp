// 330. Patching Array
#include "common.h"

class Solution {
public:
    // 贪心：miss 表示当前无法覆盖的最小值，能覆盖 [1, miss)
    int minPatches(vector<int>& nums, int n) {
        long long miss = 1; // 当前缺失的目标值
        int added = 0, i = 0;
        // 当缺失值小于等于目标值时，继续循环
        while (miss <= n) {
            if (i < (int)nums.size() && nums[i] <= miss) {
                // 当前数字可以覆盖到 miss，扩展覆盖范围并前进索引
                miss += nums[i];
                i++;
            } else {
                // 否则添加补丁 miss，覆盖范围翻倍
                miss *= 2;
                added++;
            }
        }
        return added;
    }
};
