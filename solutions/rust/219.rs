// 219. Contains Duplicate II
use std::collections::HashMap;

impl Solution {
    // 用字典记录每个数字最后出现的位置
    pub fn contains_nearby_duplicate(nums: Vec<i32>, k: i32) -> bool {
        let mut last: HashMap<i32, usize> = HashMap::new();
        for (i, num) in nums.iter().enumerate() {
            if let Some(&j) = last.get(num) {
                if i - j <= k as usize {
                    return true;
                }
            }
            last.insert(*num, i);
        }
        false
    }
}
