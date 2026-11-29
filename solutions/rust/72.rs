// 72. Edit Distance
impl Solution {
    pub fn min_distance(word1: String, word2: String) -> i32 {
        // 经典编辑距离 DP
        let w1 = word1.as_bytes();
        let w2 = word2.as_bytes();
        let m = w1.len();
        let n = w2.len();
        let mut dp = vec![vec![0i32; n + 1]; m + 1];
        for i in 0..=m {
            dp[i][0] = i as i32;
        }
        for j in 0..=n {
            dp[0][j] = j as i32;
        }
        for i in 1..=m {
            for j in 1..=n {
                if w1[i - 1] == w2[j - 1] {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j].min(dp[i][j - 1]).min(dp[i - 1][j - 1]) + 1;
                }
            }
        }
        dp[m][n]
    }
}
