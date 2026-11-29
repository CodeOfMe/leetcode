// 697. Degree of an Array
use std::collections::HashMap;

impl Solution {
    // 记录每个值的频率与首末位置，取频率等于度数的最小跨度
    pub fn find_shortest_sub_array(nums: Vec<i32>) -> i32 {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        let mut first: HashMap<i32, usize> = HashMap::new();
        let mut last: HashMap<i32, usize> = HashMap::new();
        let mut degree = 0;
        for (i, &v) in nums.iter().enumerate() {
            first.entry(v).or_insert(i);
            let c = cnt.entry(v).or_insert(0);
            *c += 1;
            last.insert(v, i);
            degree = degree.max(*c);
        }
        let mut best = i32::MAX;
        for (&v, &c) in &cnt {
            if c == degree {
                let len = (last[&v] - first[&v] + 1) as i32;
                best = best.min(len);
            }
        }
        best
    }
}
