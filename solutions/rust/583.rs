// 583. Delete Operation for Two Strings
impl Solution {
    // 计算两个字符串的最小编辑距离（只统计插入/删除）
    pub fn min_distance(word1: String, word2: String) -> i32 {
        let w1 = word1.as_bytes();
        let w2 = word2.as_bytes();
        let m = w1.len();
        let n = w2.len();
        let mut dp = vec![vec![0i32; n + 1]; m + 1];

        for i in 0..=m {
            for j in 0..=n {
                if i == 0 || j == 0 {
                    dp[i][j] = (i + j) as i32;
                } else if w1[i - 1] == w2[j - 1] {
                    // 如果字符相同，不需要编辑操作
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    // 计算插入或删除的最小编辑距离
                    dp[i][j] = (dp[i][j - 1] + 1).min(dp[i - 1][j] + 1);
                }
            }
        }
        dp[m][n]
    }
}
