// 300. Longest Increasing Subsequence
#include "common.h"
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // 贪心 + 二分：tails 存各长度递增子序列的最小结尾，size 为当前最长长度
        vector<int> tails(nums.size(), 0);
        int size = 0;
        for (int x : nums) {
            // lower_bound 找第一个 >= x 的位置
            int i = lower_bound(tails.begin(), tails.begin() + size, x) - tails.begin();
            tails[i] = x;
            size = max(i + 1, size);
        }
        return size;
    }
};
