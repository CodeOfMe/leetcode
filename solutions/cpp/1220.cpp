// 1220. Count Vowels Permutation
#include "common.h"

class Solution {
public:
    int countVowelPermutation(int n) {
        const long long mod = 1000000007LL;
        // dp[i] 表示以第 i 个元音结尾的字符串数量（0:a 1:e 2:i 3:o 4:u）
        long long dp[5] = {1, 1, 1, 1, 1};

        for (int step = 0; step < n - 1; step++) {
            long long add[5] = {0, 0, 0, 0, 0};
            add[1] = (add[1] + dp[0]) % mod;            // 'e' <- 'a'
            add[0] = (add[0] + dp[1]) % mod;            // 'a' <- 'e'
            add[2] = (add[2] + dp[1]) % mod;            // 'i' <- 'e'
            add[0] = (add[0] + dp[2]) % mod;            // 'a' <- 'i'
            add[1] = (add[1] + dp[2]) % mod;            // 'e' <- 'i'
            add[3] = (add[3] + dp[2]) % mod;            // 'o' <- 'i'
            add[4] = (add[4] + dp[2]) % mod;            // 'u' <- 'i'
            add[2] = (add[2] + dp[3]) % mod;            // 'i' <- 'o'
            add[4] = (add[4] + dp[3]) % mod;            // 'u' <- 'o'
            add[0] = (add[0] + dp[4]) % mod;            // 'a' <- 'u'
            for (int i = 0; i < 5; i++) dp[i] = add[i] % mod;
        }

        long long sum = 0;
        for (int i = 0; i < 5; i++) sum += dp[i];
        return (int)(sum % mod);
    }
};
