// 169. Majority Element
use std::collections::HashMap;

impl Solution {
    // 统计每个数字出现次数，返回出现次数最多的数字（对应 Python 的 dict + max）。
    pub fn majority_element(nums: Vec<i32>) -> i32 {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        let mut best = 0;
        let mut best_count = 0;
        for num in nums {
            let c = cnt.entry(num).or_insert(0);
            *c += 1;
            // 只在严格更大时更新，复现 Python max 取首个达到最大计数的键
            if *c > best_count {
                best_count = *c;
                best = num;
            }
        }
        best
    }
}
