// 982. Triples with Bitwise AND Equal To Zero
use std::collections::HashMap;

impl Solution {
    pub fn count_triplets(a: Vec<i32>) -> i32 {
        // 统计所有 a & b 的结果出现次数
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &a {
            for &y in &a {
                *cnt.entry(x & y).or_insert(0) += 1;
            }
        }
        // 对每个 a 与每个出现过的 k，若 a & k == 0 则累加计数
        let mut ans: i64 = 0;
        for &x in &a {
            for (&k, &c) in &cnt {
                if x & k == 0 {
                    ans += c as i64;
                }
            }
        }
        ans as i32
    }
}
