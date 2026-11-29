// 494. Target Sum
use std::collections::HashMap;

impl Solution {
    pub fn find_target_sum_ways(nums: Vec<i32>, target: i32) -> i32 {
        // 字典 {当前和: 方案数}，逐元素向 +/- 两个方向转移，最终取和为 0 的方案数。
        let mut d: HashMap<i32, i64> = HashMap::new();
        d.insert(target, 1);
        for &x in nums.iter() {
            let mut nd: HashMap<i32, i64> = HashMap::new();
            for (&k, &v) in d.iter() {
                *nd.entry(k + x).or_insert(0) += v;
                *nd.entry(k - x).or_insert(0) += v;
            }
            d = nd;
        }
        *d.get(&0).unwrap_or(&0) as i32
    }
}
