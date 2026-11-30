// 629. K Inverse Pairs Array
impl Solution {
    // 使用动态规划计算恰好含 k 个逆序对的 1..n 排列个数。
    // 滚动一维 dp：加入第 i 个数时，逆序对数目做前缀和差分。
    // 与 Python 一致，只是每步取模避免溢出（与最终取模等价）。
    pub fn k_inverse_pairs(n: i32, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        if k < 0 {
            return 0;
        }
        let k = k as usize;
        // dp 长度为 k+1，dp[0]=1 表示没有元素时逆序对为 0 的情况
        let mut dp = vec![0i64; k + 1];
        dp[0] = 1;

        for i in 2..=n {
            // 第一部分：累加前一个状态
            for j in 1..=k {
                dp[j] += dp[j - 1];
            }
            // 第二部分：减去超出范围的部分
            for j in (1..=k).rev() {
                if (j as i32) - i >= 0 {
                    dp[j] -= dp[j - i as usize];
                }
            }
            // 取模保持在范围内
            for j in 0..=k {
                dp[j] %= MOD;
                if dp[j] < 0 {
                    dp[j] += MOD;
                }
            }
        }

        (dp[k] % MOD) as i32
    }
}
