// 137. Single Number II
use std::collections::HashSet;

impl Solution {
    // 数学法：(去重和 * 3 - 原和) / 2。结果恒为偶数，整除与 Python // 一致。
    pub fn single_number(nums: Vec<i32>) -> i32 {
        let mut set: HashSet<i32> = HashSet::new();
        let mut sum_set: i64 = 0;
        let mut sum_all: i64 = 0;
        for &v in &nums {
            sum_all += v as i64;
            if set.insert(v) {
                sum_set += v as i64;
            }
        }
        ((sum_set * 3 - sum_all) / 2) as i32
    }
}
