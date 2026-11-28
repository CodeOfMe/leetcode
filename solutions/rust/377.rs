// 377. Combination Sum IV
impl Solution {
    // 组合总数：dp[s] 表示和为 s 的组合数（考虑顺序），等价于 Python 的记忆化 dfs(0)
    pub fn combination_sum4(nums: Vec<i32>, target: i32) -> i32 {
        let target = target as usize;
        let mut dp = vec![0u64; target + 1];
        dp[0] = 1;
        for s in 1..=target {
            let mut cnt = 0u64;
            for &num in &nums {
                if num <= s as i32 {
                    cnt += dp[s - num as usize];
                }
            }
            dp[s] = cnt;
        }
        dp[target] as i32
    }
}
