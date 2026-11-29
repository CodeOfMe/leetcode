// 790. Domino and Tromino Tiling
#include "common.h"
class Solution {
public:
    // dp[i][0]: 前 i 列完全铺满的方案数；dp[i][1]: 前 i 列缺一角的方案数
    int numTilings(int N) {
        vector<vector<long long>> dp(N + 1, vector<long long>(2, 0));
        dp[0][0] = 1;
        for (int i = 0; i < N; i++) {
            if (i + 1 <= N) {
                dp[i + 1][0] += dp[i][0] + dp[i][1];
                dp[i + 1][1] += dp[i][1];
            }
            if (i + 2 <= N) {
                dp[i + 2][0] += dp[i][0];
                dp[i + 2][1] += 2 * dp[i][0];
            }
        }
        return (int)(dp[N][0] % 1000000007);
    }
};
