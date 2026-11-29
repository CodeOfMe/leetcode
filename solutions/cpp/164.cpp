// 164. Maximum Gap
#include "common.h"

class Solution {
public:
    // 桶排序求最大间隔：最大间隔必出现在相邻非空桶之间
    int maximumGap(vector<int>& nums) {
        if (nums.size() < 2) return 0;

        int n = (int)nums.size();
        int mn = *min_element(nums.begin(), nums.end());
        int mx = *max_element(nums.begin(), nums.end());
        // +1 处理极端情况（所有数相同），保证桶大小至少为 1
        int bSize = std::max(1, (mx - mn) / n + 1);
        int bNum = (mx - mn) / bSize + 1;
        // 每个桶记录最小值与最大值，空桶用哨兵标记
        vector<long long> lo(bNum, LLONG_MAX), hi(bNum, LLONG_MIN);

        for (int num : nums) {
            int ind = (num - mn) / bSize;
            if (num < lo[ind]) lo[ind] = num;
            if (num > hi[ind]) hi[ind] = num;
        }

        int gap = 0;
        for (int i = 1; i < bNum; i++) {
            if (lo[i] == LLONG_MAX) {  // 空桶，并入前一个桶
                lo[i] = lo[i - 1];
                hi[i] = hi[i - 1];
            }
            gap = std::max(gap, (int)(lo[i] - hi[i - 1]));
        }
        return gap;
    }
};
