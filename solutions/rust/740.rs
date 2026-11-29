// 740. Delete and Earn
use std::collections::HashMap;

impl Solution {
    pub fn delete_and_earn(nums: Vec<i32>) -> i32 {
        // 统计每个数字的出现次数
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &nums {
            *cnt.entry(x).or_insert(0) += 1;
        }
        // 去重并排序
        let mut uniq: Vec<i32> = cnt.keys().cloned().collect();
        uniq.sort_unstable();

        let n = uniq.len();
        if n < 2 {
            // 数字少于两个，直接返回第一个数的累积值
            return if n == 0 { 0 } else { uniq[0] * cnt[&uniq[0]] };
        }

        let mut dp: Vec<i64> = vec![0; n];
        let mut maxs: Vec<i64> = vec![0; n];
        for i in 0..n {
            // 当前数字的累积值
            dp[i] = uniq[i] as i64 * cnt[&uniq[i]] as i64;

            if i >= 2 {
                if uniq[i - 1] < uniq[i] - 1 {
                    // 不相邻，可以累加到全局最大值
                    dp[i] += maxs[i - 1];
                } else {
                    dp[i] += maxs[i - 2];
                }
                maxs[i] = dp[i].max(maxs[i - 1]);
            } else if i == 1 {
                if uniq[i - 1] < uniq[i] - 1 {
                    dp[i] += dp[i - 1];
                }
                maxs[i] = dp[i].max(dp[i - 1]);
            } else {
                maxs[i] = dp[i];
            }
        }
        dp[n - 1].max(dp[n - 2]) as i32
    }
}
