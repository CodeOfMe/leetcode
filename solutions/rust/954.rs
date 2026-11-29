// 954. Array of Doubled Pairs
use std::collections::HashMap;

impl Solution {
    pub fn can_reorder_doubled(a: Vec<i32>) -> bool {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &a {
            *cnt.entry(x).or_insert(0) += 1;
        }
        let mut sorted = a.clone();
        sorted.sort_by_key(|&x| x.abs());     // 按绝对值排序后遍历
        for i in 0..sorted.len() {
            let a0 = sorted[i];
            let two = a0 * 2;
            let ha = cnt.get(&a0).copied().unwrap_or(0);
            if ha > 0 && *cnt.get(&two).unwrap_or(&0) > 0 {
                *cnt.get_mut(&a0).unwrap() -= 1;
                *cnt.get_mut(&two).unwrap() -= 1;
            } else if ha > 0 && a0 % 2 == 0 {
                let half = a0 / 2;
                if *cnt.get(&half).unwrap_or(&0) > 0 {
                    *cnt.get_mut(&a0).unwrap() -= 1;
                    *cnt.get_mut(&half).unwrap() -= 1;
                }
            }
        }
        for &x in &a {
            if cnt[&x] != 0 { return false; }
        }
        true
    }
}
