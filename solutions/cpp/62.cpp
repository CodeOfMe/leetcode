// 62. Unique Paths
#include "common.h"
class Solution {
public:
    int uniquePaths(int m, int n) {
        // dp[i][j] 表示到 (i,j) 的路径数；m 列数，n 行数
        vector<vector<int>> dp(n, vector<int>(m, 0));
        dp[0][0] = 1; // 起始点路径数为 1
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i - 1 >= 0) dp[i][j] += dp[i - 1][j];
                if (j - 1 >= 0) dp[i][j] += dp[i][j - 1];
            }
        }
        return dp[n - 1][m - 1];
    }
};
