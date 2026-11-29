// 837. New 21 Game
#include "common.h"

double new21Game(int n, int k, int w) {
    // K 为 0 或 N >= K+W 时必赢
    if (k == 0 || n >= k + w) return 1.0;
    double* dp = (double*)malloc(sizeof(double) * (size_t)(n + 1));
    dp[0] = 1.0;
    for (int i = 1; i <= n; i++) dp[i] = 0.0;
    double Wsum = 1.0, res = 0.0;
    for (int i = 1; i <= n; i++) {
        dp[i] += Wsum / w;                 // 窗口内概率和 / W
        if (i < k) Wsum += dp[i];          // 还能继续抽牌
        else res += dp[i];                 // 已在 [K, N] 区间，计入胜利概率
        if (i - w >= 0) Wsum -= dp[i - w]; // 维护滑动窗口
    }
    free(dp);
    return res;
}
