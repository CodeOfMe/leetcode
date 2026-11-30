// 62. Unique Paths
impl Solution {
    pub fn unique_paths(m: i32, n: i32) -> i32 {
        // dp[i][j] 表示到 (i,j) 的路径数；m 列数，n 行数
        let m = m as usize;
        let n = n as usize;
        let mut dp = vec![vec![0i32; m]; n];
        dp[0][0] = 1; // 起始点路径数为 1
        for i in 0..n {
            for j in 0..m {
                if i >= 1 {
                    dp[i][j] += dp[i - 1][j];
                }
                if j >= 1 {
                    dp[i][j] += dp[i][j - 1];
                }
            }
        }
        dp[n - 1][m - 1]
    }
}
