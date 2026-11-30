// 135. Candy
impl Solution {
    pub fn candy(ratings: Vec<i32>) -> i32 {
        let n = ratings.len();
        // 初始化动态规划数组，每个孩子至少得到一颗糖
        let mut dp = vec![1i64; n];

        // 从前向后遍历
        for i in 1..n {
            // 当前评分比前一个高，糖果数为前一个 + 1
            if ratings[i] > ratings[i - 1] {
                dp[i] = dp[i - 1] + 1;
            }
        }

        // 从后向前遍历
        for i in (0..n.saturating_sub(1)).rev() {
            // 当前比下一个高且糖果数不超过下一个，则重新分配
            if ratings[i] > ratings[i + 1] && dp[i] <= dp[i + 1] {
                dp[i] = dp[i + 1] + 1;
            }
        }

        // 返回糖果总数
        dp.iter().sum::<i64>() as i32
    }
}
