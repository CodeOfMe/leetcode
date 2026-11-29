// 1035. Uncrossed Lines
#include "common.h"

// 转化为最长公共子序列（LCS）的二维 DP，思路与 Python 一致。
// Python 里 dp 是 defaultdict(int)，越界（i-1 或 j-1 为 -1）取到 0，
// 这里用带一圈 0 的 (m+1)x(n+1) 表来等价表达：
//   dp[i+1][j+1] = max(dp[i][j] + (A[i] == B[j]), dp[i][j+1], dp[i+1][j])
// 结果是 dp[m][n]。
int maxUncrossedLines(int* A, int ASize, int* B, int BSize) {
    int m = ASize, n = BSize;
    int** dp = (int**)malloc(sizeof(int*) * (size_t)(m + 1));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int*)calloc((size_t)(n + 1), sizeof(int));
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int match = dp[i][j] + (A[i] == B[j] ? 1 : 0);
            int best = dp[i][j + 1];           // 相当于 dp[i - 1][j]
            if (dp[i + 1][j] > best) {         // 相当于 dp[i][j - 1]
                best = dp[i + 1][j];
            }
            if (match > best) {
                best = match;
            }
            dp[i + 1][j + 1] = best;
        }
    }
    int res = dp[m][n];
    for (int i = 0; i <= m; i++) {
        free(dp[i]);
    }
    free(dp);
    return res;
}
