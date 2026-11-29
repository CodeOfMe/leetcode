// 516. Longest Palindromic Subsequence
impl Solution {
    // 最长回文子序列。dp[i][j] 表示 s[i..j] 内最长回文子序列长度。
    // 从后往前填表，保证 dp[i+1][j-1] 已计算。
    pub fn longest_palindromic_subseq(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut dp = vec![vec![0i32; n]; n];
        for i in (0..n).rev() {
            dp[i][i] = 1; // 单个字符本身是回文
            for j in (i + 1)..n {
                if b[i] == b[j] {
                    dp[i][j] = dp[i + 1][j - 1] + 2; // 两端相等，长度 +2
                } else {
                    dp[i][j] = dp[i + 1][j].max(dp[i][j - 1]);
                }
            }
        }
        dp[0][n - 1]
    }
}
