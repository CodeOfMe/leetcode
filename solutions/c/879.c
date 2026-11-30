// 879. Profitable Schemes
#include "common.h"

// 动态规划：dp[i][j] 表示利润恰好达到（封顶到 P）为 i、人数为 j 的方案数。
// 起始状态 dp[0][0] = 1（不选任何团队）。逐团队逆序更新，避免重复使用同一团队。
// 由于方案数可能很大，这里在每次累加时取模，与 Python 末尾取模结果等价。
int profitableSchemes(int G, int P, int* group, int groupSize, int* profit, int profitSize) {
    const int MOD = 1000000007;
    // dp[(P+1)][(G+1)]，用一维展平存储
    int* dp = (int*)calloc((size_t)(P + 1) * (G + 1), sizeof(int));
    dp[0] = 1;  // dp[0][0]

    for (int t = 0; t < profitSize; t++) {
        int p = profit[t], g = group[t];
        // 利润从 P 到 0 逆序遍历
        for (int i = P; i >= 0; i--) {
            // 人数从 G-g 到 0 逆序遍历，保证数据正确更新
            for (int j = G - g; j >= 0; j--) {
                int ni = i + p; if (ni > P) ni = P;  // min(i+p, P)
                int* cell = &dp[(size_t)ni * (G + 1) + (j + g)];
                *cell = (*cell + dp[(size_t)i * (G + 1) + j]) % MOD;
            }
        }
    }

    // 返回 dp[P][*] 之和取模
    long long ans = 0;
    for (int j = 0; j <= G; j++) ans += dp[(size_t)P * (G + 1) + j];
    free(dp);
    return (int)(ans % MOD);
}
