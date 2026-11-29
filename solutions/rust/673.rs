// 673. Number of Longest Increasing Subsequence
impl Solution {
    // dp[j] = (以 j 结尾的 LIS 长度, 该长度的数量)
    pub fn find_number_of_lis(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n == 0 {
            return 0;
        }
        let mut dp = vec![(1i32, 1i32); n];
        for i in 0..n.saturating_sub(1) {
            for j in i + 1..n {
                if nums[j] > nums[i] {
                    if dp[i].0 >= dp[j].0 {
                        dp[j] = (dp[i].0 + 1, dp[i].1);
                    } else if dp[i].0 == dp[j].0 - 1 {
                        dp[j].1 += dp[i].1;
                    }
                }
            }
        }
        // 排序后统计最长长度的数量之和
        dp.sort();
        let max_len = dp[n - 1].0;
        dp.iter().filter(|d| d.0 == max_len).map(|d| d.1 as i64).sum::<i64>() as i32
    }
}
