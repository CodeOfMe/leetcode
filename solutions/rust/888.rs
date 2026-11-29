// 888. Fair Candy Swap
use std::collections::HashSet;

impl Solution {
    pub fn fair_candy_swap(a: Vec<i32>, b: Vec<i32>) -> Vec<i32> {
        // 集合 A，提高查找效率
        let set_a: HashSet<i32> = a.iter().cloned().collect();
        let sum_a: i64 = a.iter().map(|&x| x as i64).sum();
        let sum_b: i64 = b.iter().map(|&x| x as i64).sum();
        let diff = (sum_a - sum_b) / 2; // 双方糖果差值的一半
        for &c in &b {
            // c + diff 是否在集合 A 中
            let cand = c as i64 + diff;
            if cand >= i32::MIN as i64 && cand <= i32::MAX as i64 {
                let cand = cand as i32;
                if set_a.contains(&cand) {
                    return vec![cand, c];
                }
            }
        }
        vec![]
    }
}
