// 837. New 21 Game
#include "common.h"
class Solution {
public:
    double new21Game(int N, int K, int W) {
        if (K == 0 || N >= K + W) return 1.0;
        vector<double> dp(N + 1, 0.0);
        dp[0] = 1.0;
        double Wsum = 1.0, res = 0.0;
        for (int i = 1; i <= N; i++) {
            dp[i] += Wsum / W;                 // 窗口内概率和 / W
            if (i < K) Wsum += dp[i];          // 还能继续抽牌
            else res += dp[i];                 // 已在 [K,N]，计入胜利概率
            if (i - W >= 0) Wsum -= dp[i - W]; // 维护滑动窗口
        }
        return res;
    }
};
