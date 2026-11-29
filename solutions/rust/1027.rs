// 1027. Longest Arithmetic Subsequence
use std::collections::HashMap;

impl Solution {
    // dp[j][diff] 为以 A[j] 结尾、公差为 diff 的最长等差子序列长度（不含首项，最后 +1）
    pub fn longest_arith_seq_length(a: Vec<i32>) -> i32 {
        let n = a.len();
        let mut dp: Vec<HashMap<i32, i32>> = vec![HashMap::new(); n];
        let mut best = 0;
        for i in 0..n {
            for j in i + 1..n {
                let diff = a[j] - a[i];
                let cand = dp[i].get(&diff).copied().unwrap_or(0) + 1;
                let e = dp[j].entry(diff).or_insert(0);
                if cand > *e {
                    *e = cand;
                }
                best = best.max(*e);
            }
        }
        best + 1
    }
}
