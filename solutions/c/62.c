// 62. Unique Paths
#include "common.h"

int uniquePaths(int m, int n) {
    // dp[i][j] 表示到 (i,j) 的路径数
    int** dp = (int**)malloc(sizeof(int*) * n);
    for (int i = 0; i < n; i++) {
        dp[i] = (int*)calloc(m, sizeof(int));
    }
    dp[0][0] = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i - 1 >= 0) dp[i][j] += dp[i - 1][j];
            if (j - 1 >= 0) dp[i][j] += dp[i][j - 1];
        }
    }
    int ans = dp[n - 1][m - 1];
    for (int i = 0; i < n; i++) free(dp[i]);
    free(dp);
    return ans;
}
