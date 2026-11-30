// 260. Single Number III
use std::collections::HashMap;

impl Solution {
    // 统计每个元素出现次数，返回只出现一次的两个数（按首次出现顺序，与 Counter 一致）。
    pub fn single_number(nums: Vec<i32>) -> Vec<i32> {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        let mut order: Vec<i32> = Vec::new(); // 记录首次出现顺序
        for &x in nums.iter() {
            let c = cnt.entry(x).or_insert(0);
            if *c == 0 {
                order.push(x);
            }
            *c += 1;
        }
        let mut res: Vec<i32> = Vec::new();
        for &x in order.iter() {
            if cnt[&x] == 1 {
                res.push(x);
            }
        }
        res
    }
}
