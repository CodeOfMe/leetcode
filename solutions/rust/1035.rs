// 1035. Uncrossed Lines
impl Solution {
    // 等价于最长公共子序列（LCS）的二维 DP，与 Python 的 dp[i, j] 递推一致：
    //   dp[i][j] = max(dp[i-1][j-1] + (A[i]==B[j]), dp[i-1][j], dp[i][j-1])
    // Python 用 defaultdict(int)，越界（含负下标）取 0，这里用多留一圈 0 的
    // (m+1)x(n+1) 表等价实现，答案是 dp[m][n]。
    pub fn max_uncrossed_lines(a: Vec<i32>, b: Vec<i32>) -> i32 {
        let (m, n) = (a.len(), b.len());
        let mut dp = vec![vec![0i32; n + 1]; m + 1];
        for i in 0..m {
            for j in 0..n {
                let match_ = dp[i][j] + if a[i] == b[j] { 1 } else { 0 };
                let mut best = match_.max(dp[i][j + 1]); // dp[i-1][j]
                best = best.max(dp[i + 1][j]);           // dp[i][j-1]
                dp[i + 1][j + 1] = best;
            }
        }
        dp[m][n]
    }
}
