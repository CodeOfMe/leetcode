// 217. Contains Duplicate
use std::collections::HashSet;

impl Solution {
    // 用哈希集合模拟 Python 的 dict 判重
    pub fn contains_duplicate(nums: Vec<i32>) -> bool {
        let mut seen: HashSet<i32> = HashSet::new();
        for x in nums {
            if !seen.insert(x) {
                return true;
            }
        }
        false
    }
}
