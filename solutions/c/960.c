// 960. Delete Columns to Make Sorted III
#include "common.h"

int minDeletionSize(char** A, int ASize) {
    int m = ASize, n = (int)strlen(A[0]);
    int* dp = (int*)malloc(sizeof(int) * n);
    for (int j = 0; j < n; j++) dp[j] = 1; // 每列至少保留 1

    // 求可保留列构成的最长递增子序列（列间逐行非降）
    for (int j = 1; j < n; j++)
        for (int i = 0; i < j; i++) {
            bool ok = true;
            for (int k = 0; k < m; k++) if (A[k][i] > A[k][j]) { ok = false; break; }
            if (ok && dp[i] + 1 > dp[j]) dp[j] = dp[i] + 1;
        }

    int mx = 0;
    for (int j = 0; j < n; j++) if (dp[j] > mx) mx = dp[j];
    free(dp);
    return n - mx;
}
