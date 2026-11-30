// 368. Largest Divisible Subset
impl Solution {
    // dp[i] 保存以 nums[i] 结尾的最大可整除子集（nums 已升序排序）。
    // 双重循环枚举 i<j，若 dp[j] 末尾能被 dp[i] 末尾整除且 dp[i] 更长，则接上 dp[j] 末尾。
    pub fn largest_divisible_subset(mut nums: Vec<i32>) -> Vec<i32> {
        nums.sort_unstable();
        let n = nums.len();
        let mut dp: Vec<Vec<i32>> = nums.iter().map(|&x| vec![x]).collect();

        for i in 0..n.saturating_sub(1) {
            for j in (i + 1)..n {
                let last_j = dp[j][dp[j].len() - 1];
                let last_i = dp[i][dp[i].len() - 1];
                if last_j % last_i == 0 && dp[i].len() >= dp[j].len() {
                    let mut nxt = dp[i].clone();
                    nxt.push(last_j);
                    dp[j] = nxt;
                }
            }
        }

        if dp.is_empty() {
            return vec![];
        }
        // 取最长的子集（Python 用稳定排序按长度取最后一个）
        let mut best = 0;
        for i in 1..n {
            if dp[i].len() > dp[best].len() {
                best = i;
            }
        }
        dp[best].clone()
    }
}
