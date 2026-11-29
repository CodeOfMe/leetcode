// 1043. Partition Array for Maximum Sum
#include "common.h"

class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& A, int K) {
        int N = A.size();
        vector<int> dp(N + K, 0);
        for (int i = 0; i < N; i++) {
            int curMax = 0;
            for (int k = 1; k <= K && k <= i + 1; k++) {
                curMax = max(curMax, A[i - k + 1]);
                int prev = (i - k >= 0) ? dp[i - k] : 0; // Python dp[-1]=0
                dp[i] = max(dp[i], prev + curMax * k);
            }
        }
        return dp[N - 1];
    }
};
