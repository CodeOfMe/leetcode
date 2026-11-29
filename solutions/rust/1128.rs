// 1128. Number of Equivalent Domino Pairs
use std::collections::HashMap;

impl Solution {
    pub fn num_equiv_domino_pairs(dominoes: Vec<Vec<i32>>) -> i32 {
        let mut count: HashMap<i32, i32> = HashMap::new(); // 排序后的骨牌 -> 出现次数
        for d in &dominoes {
            let (a, b) = (d[0].min(d[1]), d[0].max(d[1])); // sorted
            *count.entry(a * 10 + b).or_insert(0) += 1;
        }
        let mut res = 0i64;
        for &v in count.values() {
            res += (v as i64) * (v as i64 - 1) / 2; // 组合数 C(v,2)
        }
        res as i32
    }
}
