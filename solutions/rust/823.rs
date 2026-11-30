// 823. Binary Trees With Factors
use std::collections::HashMap;

impl Solution {
    // 排序后 DP：trees[x] = 1 + sum(trees[f] * trees[x/f])，对每个能整除且商也在集合中的因子 f。
    // 结果对 1e9+7 取模。
    pub fn num_factored_binary_trees(mut a: Vec<i32>) -> i32 {
        a.sort_unstable();
        const MOD: i64 = 1_000_000_007;
        let mut trees: HashMap<i64, i64> = HashMap::new();
        let mut res: i64 = 0;
        for i in 0..a.len() {
            let num = a[i] as i64;
            let mut cnt: i64 = 1; // 基础情况：单节点
            for j in 0..i {
                let f = a[j] as i64;
                if num % f == 0 {
                    let other = num / f;
                    if let Some(&t) = trees.get(&other) {
                        cnt = (cnt + trees[&f] * t) % MOD;
                    }
                }
            }
            trees.insert(num, cnt);
            res = (res + cnt) % MOD;
        }
        res as i32
    }
}
