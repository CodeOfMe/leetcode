// 525. Contiguous Array
use std::collections::HashMap;

impl Solution {
    // 在只含 0 和 1 的数组里，找含相同数量 0 和 1 的最长连续子数组。
    // 把 0 记为 -1、1 记为 +1，前缀和相同的两处之间 0/1 数量相等。
    pub fn find_max_length(nums: Vec<i32>) -> i32 {
        let mut ind: HashMap<i32, i32> = HashMap::new();
        ind.insert(0, -1); // 前缀和 -> 首次出现的下标
        let mut res = 0;
        let mut sm = 0;
        for (i, &num) in nums.iter().enumerate() {
            let i = i as i32;
            sm += if num == 1 { 1 } else { -1 }; // 遇到 1 加 1，遇到 0 减 1
            if let Some(&j) = ind.get(&sm) {
                res = res.max(i - j);
            } else {
                ind.insert(sm, i);
            }
        }
        res
    }
}
