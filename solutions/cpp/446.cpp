// 446. Arithmetic Slices II - Subsequence
#include "common.h"

class Solution {
public:
    // dp[j] 记录以 j 结尾、差值为 diff 的弱等差子序列个数（差值用 long long 防溢出）
    int numberOfArithmeticSlices(vector<int>& A) {
        int n = (int)A.size();
        vector<unordered_map<long long, int>> dp(n);
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < j; i++) {
                long long diff = (long long)A[j] - A[i];
                dp[j][diff] += dp[i].count(diff) ? dp[i][diff] : 1;
                if (dp[i].count(diff)) {
                    res += dp[i][diff];
                    dp[j][diff] += 1;
                }
            }
        }
        return res;
    }
};
