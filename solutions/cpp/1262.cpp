// 1262. Greatest Sum Divisible by Three
#include "common.h"
class Solution {
public:
    // dp[i] 为当前选取若干数之和 mod 3 == i 的最大和；逐数转移
    int maxSumDivThree(vector<int>& nums) {
        const int NEG = -1000000000;
        vector<int> dp = {0, NEG, NEG};
        for (int num : nums) {
            vector<int> ndp(3);
            for (int i = 0; i < 3; i++) {
                int prev = dp[((i - num) % 3 + 3) % 3];
                ndp[i] = max(dp[i], prev + num);
            }
            dp = ndp;
        }
        return dp[0];
    }
};
