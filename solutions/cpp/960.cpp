// 960. Delete Columns to Make Sorted III
#include "common.h"
class Solution {
public:
    int minDeletionSize(vector<string>& A) {
        int m = A.size(), n = A[0].size();
        vector<int> dp(n, 1);                  // 每列至少保留 1
        // 求可保留列的最长递增子序列（列间逐行非降）
        for (int j = 1; j < n; j++)
            for (int i = 0; i < j; i++) {
                bool ok = true;
                for (int k = 0; k < m; k++) if (A[k][i] > A[k][j]) { ok = false; break; }
                if (ok) dp[j] = max(dp[j], dp[i] + 1);
            }
        return n - *max_element(dp.begin(), dp.end());
    }
};
