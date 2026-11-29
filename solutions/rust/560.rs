// 560. Subarray Sum Equals K
use std::collections::HashMap;

impl Solution {
    // 前缀和 + 哈希计数：统计 sm - k 出现过的次数即为满足条件的子数组数
    pub fn subarray_sum(nums: Vec<i32>, k: i32) -> i32 {
        let mut sums: HashMap<i32, i32> = HashMap::new();
        let mut res = 0;
        let mut sm = 0;
        for i in 0..nums.len() {
            *sums.entry(sm).or_insert(0) += 1; // 记录当前前缀和出现次数
            sm += nums[i];
            if let Some(&c) = sums.get(&(sm - k)) {
                res += c;
            }
        }
        res
    }
}
