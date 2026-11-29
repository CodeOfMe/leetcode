// 516. Longest Palindromic Subsequence
#include "common.h"

// 最长回文子序列。dp[i][j] 表示 s[i..j] 内最长回文子序列长度。
// 从后往前填表，保证 dp[i+1][j-1] 已计算。
int longestPalindromeSubseq(char* s) {
    int n = (int)strlen(s);
    // dp 为 n x n 的二维数组
    int** dp = (int**)malloc(sizeof(int*) * n);
    for (int i = 0; i < n; i++) dp[i] = (int*)calloc(n, sizeof(int));

    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = 1;   // 单个字符本身是回文
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j])
                dp[i][j] = dp[i + 1][j - 1] + 2;   // 两端相等，长度 +2
            else
                dp[i][j] = dp[i + 1][j] > dp[i][j - 1] ? dp[i + 1][j] : dp[i][j - 1];
        }
    }

    int res = dp[0][n - 1];
    for (int i = 0; i < n; i++) free(dp[i]);
    free(dp);
    return res;
}
