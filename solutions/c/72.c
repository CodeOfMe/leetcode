// 72. Edit Distance
#include "common.h"

// 经典编辑距离 DP
int minDistance(char* word1, char* word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int** dp = (int**)malloc(sizeof(int*) * (m + 1));
    for (int i = 0; i <= m; i++) dp[i] = (int*)malloc(sizeof(int) * (n + 1));
    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else {
                int a = dp[i - 1][j], b = dp[i][j - 1], c = dp[i - 1][j - 1];
                int mn = a < b ? a : b;
                if (c < mn) mn = c;
                dp[i][j] = mn + 1;
            }
        }
    int ans = dp[m][n];
    for (int i = 0; i <= m; i++) free(dp[i]);
    free(dp);
    return ans;
}
