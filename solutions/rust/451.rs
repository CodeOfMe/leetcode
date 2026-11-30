// 451. Sort Characters By Frequency
use std::collections::HashMap;

impl Solution {
    // 统计每个字符频率，按频率降序重排
    pub fn frequency_sort(s: String) -> String {
        let mut cnt: HashMap<char, i32> = HashMap::new();
        for c in s.chars() {
            *cnt.entry(c).or_insert(0) += 1;
        }
        let mut items: Vec<(char, i32)> = cnt.into_iter().collect();
        items.sort_by(|a, b| b.1.cmp(&a.1));
        let mut res = String::new();
        for (k, v) in items {
            for _ in 0..v {
                res.push(k);
            }
        }
        res
    }
}
