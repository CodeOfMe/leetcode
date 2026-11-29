// 1223. Dice Roll Simulation
#include "common.h"

class Solution {
public:
    // n: 模拟投掷的次数；rollMax: 每个面最多能连续出现的次数
    // 返回 n 次投掷后所有合法序列数量，对 10^9 + 7 取模
    // 注意：Python 用大整数最后取模，这里对每步取模，模运算下结果一致
    int dieSimulator(int n, vector<int>& rollMax) {
        const long long mod = 1000000007LL;
        int K = *max_element(rollMax.begin(), rollMax.end()); // 骰子最大点数

        // dp[i][j][k]：第 i 次投掷（0 起）后，最后一面为 j、该面连续出现 k+1 次的序列数
        vector<vector<vector<long long>>> dp(
            n, vector<vector<long long>>(6, vector<long long>(K, 0)));

        // 初始化基础状态：第一次投掷每个面出现一次的情况各有一种
        for (int j = 0; j < 6; j++) dp[0][j][0] = 1;

        // 动态规划填表过程
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < 6; j++) {
                // 上一次投掷为不同面：连续次数为 0
                long long s = 0;
                for (int t = 0; t < 6; t++) {
                    if (t == j) continue;
                    for (int k = 0; k < rollMax[t]; k++) {
                        s += dp[i - 1][t][k];
                        if (s > (1LL << 60)) s %= mod;
                    }
                }
                dp[i][j][0] = (dp[i][j][0] + s) % mod;

                // 上一次投掷为相同面：连续次数 +1
                for (int k = 1; k < rollMax[j]; k++) {
                    dp[i][j][k] = dp[i - 1][j][k - 1] % mod;
                }
            }
        }

        // 结果计算：所有可能组合数量求和对 10^9 + 7 取模
        long long res = 0;
        for (int j = 0; j < 6; j++)
            for (int k = 0; k < K; k++) res = (res + dp[n - 1][j][k]) % mod;
        return (int)res;
    }
};
