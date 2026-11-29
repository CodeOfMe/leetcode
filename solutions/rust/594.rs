// 594. Longest Harmonious Subsequence
use std::collections::HashMap;

impl Solution {
    pub fn find_lhs(nums: Vec<i32>) -> i32 {
        let mut dic: HashMap<i32, i32> = HashMap::new();
        for &num in &nums {
            *dic.entry(num).or_insert(0) += 1;
        }
        let mut res = 0;
        for (&k, &v) in &dic {
            if let Some(&c) = dic.get(&(k + 1)) {
                res = res.max(v + c);
            }
        }
        res
    }
}
