// 10. Regular Expression Matching
impl Solution {
    // 用 2D DP 实现 '.' 与 '*' 全串匹配：dp[i][j] 表示 s 前 i 个字符能否被 p 前 j 个匹配
    pub fn is_match(s: String, p: String) -> bool {
        let s = s.as_bytes();
        let p = p.as_bytes();
        let n = s.len();
        let m = p.len();
        let match_char = |sc: u8, pc: u8| -> bool { pc == b'.' || sc == pc };
        let mut dp = vec![vec![false; m + 1]; n + 1];
        dp[0][0] = true;
        let mut j = 2;
        while j <= m {
            if p[j - 1] == b'*' {
                dp[0][j] = dp[0][j - 2];
            }
            j += 1;
        }
        for i in 1..=n {
            for j in 1..=m {
                if p[j - 1] == b'*' {
                    dp[i][j] = dp[i][j - 2]; // '*' 匹配零个
                    if match_char(s[i - 1], p[j - 2]) {
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                    }
                } else if match_char(s[i - 1], p[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }
        dp[n][m]
    }
}
