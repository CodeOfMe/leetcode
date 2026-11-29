// 1207. Unique Number of Occurrences
use std::collections::{HashMap, HashSet};

impl Solution {
    // 统计每个数字出现次数，再检查这些次数是否唯一
    pub fn unique_occurrences(arr: Vec<i32>) -> bool {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &arr {
            *cnt.entry(x).or_insert(0) += 1;
        }
        let mut seen: HashSet<i32> = HashSet::new();
        for &v in cnt.values() {
            if !seen.insert(v) {
                return false; // 次数重复
            }
        }
        true
    }
}
