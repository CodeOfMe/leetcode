// 1043. Partition Array for Maximum Sum
#include "common.h"

int maxSumAfterPartitioning(int* A, int ASize, int K) {
    int N = ASize;
    int* dp = (int*)calloc(N + K, sizeof(int));

    for (int i = 0; i < N; i++) {
        int curMax = 0;
        for (int k = 1; k <= K && k <= i + 1; k++) {
            // 更新当前子区间最大值
            int v = A[i - k + 1];
            if (v > curMax) curMax = v;
            // dp[i-k]，注意 Python 中 dp[-1] 取末位仍为 0，这里 i-k<0 当作 0
            int prev = (i - k >= 0) ? dp[i - k] : 0;
            int cand = prev + curMax * k;
            if (cand > dp[i]) dp[i] = cand;
        }
    }
    int ans = dp[N - 1];
    free(dp);
    return ans;
}
