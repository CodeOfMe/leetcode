// 1248. Count Number of Nice Subarrays
#include "common.h"
class Solution {
public:
    // 奇数下标列表加哨兵 -1 与 n；对每个恰含 k 个奇数的窗口累加左右可选数之积
    int numberOfSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> odds{-1};
        for (int i = 0; i < n; i++) if (nums[i] % 2 == 1) odds.push_back(i);
        odds.push_back(n);
        int ans = 0;
        for (int j = k; j < (int)odds.size() - 1; j++)
            ans += (odds[j - k + 1] - odds[j - k]) * (odds[j + 1] - odds[j]);
        return ans;
    }
};
