// 1027. Longest Arithmetic Subsequence
#include "common.h"
class Solution {
public:
    // dp[j][diff] 为以 A[j] 结尾、公差为 diff 的最长等差子序列长度（不含首项，最后 +1）
    int longestArithSeqLength(vector<int>& A) {
        int n = (int)A.size();
        vector<unordered_map<int, int>> dp(n);
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int diff = A[j] - A[i];
                int cand = dp[i][diff] + 1;
                if (cand > dp[j][diff]) dp[j][diff] = cand;
                best = max(best, dp[j][diff]);
            }
        return best + 1;
    }
};
