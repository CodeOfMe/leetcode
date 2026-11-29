// 1124. Longest Well-Performing Interval
use std::collections::HashMap;

impl Solution {
    pub fn longest_wpi(hours: Vec<i32>) -> i32 {
        let mut res = 0i32;
        let mut score = 0i32;
        let mut seen: HashMap<i32, i32> = HashMap::new(); // 分数 -> 首次出现的索引
        for (i, &h) in hours.iter().enumerate() {
            let i = i as i32;
            score += if h > 8 { 1 } else { -1 };
            if score > 0 {
                res = i + 1;
            }
            seen.entry(score).or_insert(i); // setdefault
            if let Some(&j) = seen.get(&(score - 1)) {
                res = res.max(i - j);
            }
        }
        res
    }
}
