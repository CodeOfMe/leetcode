// 446. Arithmetic Slices II - Subsequence
use std::collections::HashMap;

impl Solution {
    // dp[j] 记录以 j 结尾、差值为 diff 的弱等差子序列个数（差值用 i64 防溢出）
    pub fn number_of_arithmetic_slices(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut dp: Vec<HashMap<i64, i64>> = vec![HashMap::new(); n];
        let mut res: i64 = 0;
        for j in 0..n {
            for i in 0..j {
                let diff = nums[j] as i64 - nums[i] as i64;
                let base = *dp[i].get(&diff).unwrap_or(&1); // dp[i].get(diff, 1)
                *dp[j].entry(diff).or_insert(0) += base;
                if let Some(&c) = dp[i].get(&diff) {
                    res += c;
                    *dp[j].entry(diff).or_insert(0) += 1;
                }
            }
        }
        res as i32
    }
}
