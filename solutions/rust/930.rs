// 930. Binary Subarrays With Sum
use std::collections::HashMap;

impl Solution {
    // 用哈希表记录前缀和出现次数，累加和为 goal 的连续子数组数量
    pub fn num_subarrays_with_sum(a: Vec<i32>, goal: i32) -> i32 {
        // sums 记录前缀和出现次数
        let mut sums: HashMap<i32, i32> = HashMap::new();
        let (mut res, mut sm) = (0i32, 0i32);
        for &a in &a {
            sm += a;
            res += sums.get(&(sm - goal)).cloned().unwrap_or(0)
                + if sm == goal { 1 } else { 0 };
            *sums.entry(sm).or_insert(0) += 1;
        }
        res
    }
}
