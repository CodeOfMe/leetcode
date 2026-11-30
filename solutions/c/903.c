// 903. Valid Permutations for DI Sequence
#include "common.h"

// dp[j] 表示满足前缀约束、且当前末尾排第 j 小的排列数。
// 遇到 'I' 递增：去掉末尾，前缀和从左往右累加。
// 遇到 'D' 递减：去掉开头，后缀和从右往左累加。
// 中间累加对 1e9+7 取模（与 Python 末尾取模结果一致，避免溢出）。
int numPermsDISequence(char* s) {
    const long long MOD = 1000000007LL;
    int n = (int)strlen(s);
    long long *dp = (long long*)malloc(sizeof(long long) * (n + 1));
    int len = n + 1;
    for (int i = 0; i < len; i++) dp[i] = 1;

    for (int idx = 0; idx < n; idx++) {
        if (s[idx] == 'I') {
            // 处理递增序列：dp = dp[:-1]
            len -= 1;
            for (int i = 1; i < len; i++)
                dp[i] = (dp[i] + dp[i - 1]) % MOD;
        } else {
            // 处理递减序列：dp = dp[1:]
            for (int i = 0; i + 1 < len; i++) dp[i] = dp[i + 1];
            len -= 1;
            for (int i = len - 2; i >= 0; i--)
                dp[i] = (dp[i] + dp[i + 1]) % MOD;
        }
    }

    int res = (int)(dp[0] % MOD);
    free(dp);
    return res;
}
