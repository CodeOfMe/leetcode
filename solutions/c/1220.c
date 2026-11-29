// 1220. Count Vowels Permutation
#include "common.h"

int countVowelPermutation(int n) {
    const long long mod = 1000000007LL;
    // dp[i] 表示以第 i 个元音结尾的字符串数量（0:a 1:e 2:i 3:o 4:u）
    long long dp[5] = {1, 1, 1, 1, 1};

    for (int step = 0; step < n - 1; step++) {
        long long add[5] = {0, 0, 0, 0, 0};
        // 'a' 结尾由上一状态 'e' 转换而来
        add[1] = (add[1] + dp[0]) % mod;
        // 'e' 结尾可由 'a' 或 'i' 转换而来
        add[0] = (add[0] + dp[1]) % mod;
        add[2] = (add[2] + dp[1]) % mod;
        // 'i' 结尾可由 'e','o','u' 转换而来
        add[0] = (add[0] + dp[2]) % mod;
        add[1] = (add[1] + dp[2]) % mod;
        add[3] = (add[3] + dp[2]) % mod;
        add[4] = (add[4] + dp[2]) % mod;
        // 'o' 结尾可由 'i' 转换而来
        add[2] = (add[2] + dp[3]) % mod;
        add[4] = (add[4] + dp[3]) % mod;
        // 'u' 结尾仅由上一状态 'i' 转换而来
        add[0] = (add[0] + dp[4]) % mod;

        for (int i = 0; i < 5; i++) dp[i] = add[i] % mod;
    }

    long long sum = 0;
    for (int i = 0; i < 5; i++) sum += dp[i];
    return (int)(sum % mod);
}
