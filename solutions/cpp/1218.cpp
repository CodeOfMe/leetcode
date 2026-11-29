// 1218. Longest Arithmetic Subsequence of Given Difference
#include "common.h"

class Solution {
public:
    // dp[x] 记录以值 x 结尾的最长等差子序列长度
    int longestSubsequence(vector<int>& arr, int d) {
        unordered_map<int, int> dp;
        int res = 0;
        for (int a : arr) {
            int v = std::max(dp[a], dp[a - d] + 1);
            dp[a] = v;
            res = std::max(res, v);
        }
        return res;
    }
};
