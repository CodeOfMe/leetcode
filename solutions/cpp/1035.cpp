// 1035. Uncrossed Lines
#include "common.h"

class Solution {
public:
    // 等价于最长公共子序列（LCS）的二维 DP，与 Python 的 dp[i,j] 递推一致：
    //   dp[i][j] = max(dp[i-1][j-1] + (A[i]==B[j]), dp[i-1][j], dp[i][j-1])
    // Python 用 defaultdict(int)，越界（含负下标）一律取 0，
    // 这里用多留一圈 0 的 (m+1)x(n+1) 表等价实现，答案为 dp[m][n]。
    int maxUncrossedLines(vector<int>& A, vector<int>& B) {
        int m = (int)A.size(), n = (int)B.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int match = dp[i][j] + (A[i] == B[j] ? 1 : 0);
                int best = max(match, dp[i][j + 1]);      // dp[i-1][j]
                best = max(best, dp[i + 1][j]);           // dp[i][j-1]
                dp[i + 1][j + 1] = best;
            }
        }
        return dp[m][n];
    }
};
