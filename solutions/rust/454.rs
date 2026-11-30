// 454. 4Sum II
use std::collections::HashMap;

impl Solution {
    // 统计 A+B 所有两数之和的频次，再累加 -(C+D) 在其中的出现次数
    pub fn four_sum_count(nums1: Vec<i32>, nums2: Vec<i32>, nums3: Vec<i32>, nums4: Vec<i32>) -> i32 {
        let mut ab: HashMap<i32, i32> = HashMap::new();
        for &a in &nums1 {
            for &b in &nums2 {
                *ab.entry(a + b).or_insert(0) += 1;
            }
        }
        let mut res = 0i64;
        for &c in &nums3 {
            for &d in &nums4 {
                if let Some(&v) = ab.get(&(-c - d)) {
                    res += v as i64;
                }
            }
        }
        res as i32
    }
}
