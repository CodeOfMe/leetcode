// 790. Domino and Tromino Tiling
impl Solution {
    // dp[i][0]: 前 i 列完全铺满的方案数；dp[i][1]: 前 i 列缺一角的方案数
    pub fn num_tilings(n: i32) -> i32 {
        let n = n as usize;
        let mut dp = vec![[0i64; 2]; n + 1];
        dp[0][0] = 1;
        for i in 0..n {
            if i + 1 <= n {
                dp[i + 1][0] += dp[i][0] + dp[i][1];
                dp[i + 1][1] += dp[i][1];
            }
            if i + 2 <= n {
                dp[i + 2][0] += dp[i][0];
                dp[i + 2][1] += 2 * dp[i][0];
            }
        }
        (dp[n][0] % 1_000_000_007) as i32
    }
}
