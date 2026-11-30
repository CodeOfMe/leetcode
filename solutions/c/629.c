// 629. K Inverse Pairs Array
#include "common.h"

// 使用动态规划计算恰好含 k 个逆序对的 1..n 排列个数。
// 滚动一维 dp：加入第 i 个数时，逆序对数目的贡献做前缀和差分。
// 与 Python 版本算法一致，只是每步取模避免整数溢出（与最终取模等价）。
#define MOD 1000000007LL

int kInversePairs(int n, int k) {
    if (k < 0) return 0;
    // dp 长度为 k+1，dp[0]=1 表示没有元素时逆序对为 0 的情况
    long long* dp = (long long*)malloc(sizeof(long long) * (k + 1));
    for (int j = 0; j <= k; j++) dp[j] = 0;
    dp[0] = 1;

    for (int i = 2; i <= n; i++) {           // 遍历 n 的取值
        for (int j = 1; j <= k; j++) {        // 第一部分：累加前一个状态
            dp[j] += dp[j - 1];
        }
        for (int j = k; j >= 1; j--) {        // 第二部分：减去超出范围的部分
            if (j - i >= 0) dp[j] -= dp[j - i];
        }
        // 取模保持数值在范围内（Python 里是最后才取模，等价）
        for (int j = 0; j <= k; j++) {
            dp[j] %= MOD;
            if (dp[j] < 0) dp[j] += MOD;
        }
    }

    int res = (int)(dp[k] % MOD);
    if (res < 0) res += MOD;
    free(dp);
    return res;
}
