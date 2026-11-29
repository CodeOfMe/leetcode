// 1262. Greatest Sum Divisible by Three
impl Solution {
    // dp[i] 为当前选取若干数之和 mod 3 == i 的最大和；逐数转移
    pub fn max_sum_div_three(nums: Vec<i32>) -> i32 {
        const NEG: i32 = -1_000_000_000;
        let mut dp = [0, NEG, NEG];
        for num in nums {
            let mut ndp = dp;
            for i in 0..3 {
                let r = ((i as i32 - num) % 3 + 3) % 3;
                let prev = dp[r as usize];
                ndp[i] = dp[i].max(prev + num);
            }
            dp = ndp;
        }
        dp[0]
    }
}
