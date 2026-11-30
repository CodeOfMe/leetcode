// 903. Valid Permutations for DI Sequence
impl Solution {
    // dp[j] 表示满足前缀约束、且当前末尾排第 j 小的排列数。
    // 遇到 'I' 递增：去掉末尾，前缀和从左往右累加。
    // 遇到 'D' 递减：去掉开头，后缀和从右往左累加。
    // 中间累加对 1e9+7 取模（与 Python 末尾取模结果一致，避免溢出）。
    pub fn num_perms_di_sequence(s: String) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = s.len();
        let mut dp = vec![1i64; n + 1];
        let mut len = n + 1;

        for c in s.chars() {
            if c == 'I' {
                // 处理递增序列：dp = dp[:-1]
                len -= 1;
                for i in 1..len {
                    dp[i] = (dp[i] + dp[i - 1]) % MOD;
                }
            } else {
                // 处理递减序列：dp = dp[1:]
                for i in 0..len - 1 {
                    dp[i] = dp[i + 1];
                }
                len -= 1;
                for i in (0..len.saturating_sub(1)).rev() {
                    if i + 1 < len {
                        dp[i] = (dp[i] + dp[i + 1]) % MOD;
                    }
                }
            }
        }
        (dp[0] % MOD) as i32
    }
}
