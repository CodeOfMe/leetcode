// 1218. Longest Arithmetic Subsequence of Given Difference
use std::collections::HashMap;

impl Solution {
    // dp[x] 记录以值 x 结尾的最长等差子序列长度
    pub fn longest_subsequence(arr: Vec<i32>, d: i32) -> i32 {
        let mut dp: HashMap<i32, i32> = HashMap::new();
        let mut res = 0;
        for &a in &arr {
            let cur = *dp.get(&a).unwrap_or(&0);
            let cand = *dp.get(&(a - d)).unwrap_or(&0) + 1;
            let v = cur.max(cand);
            dp.insert(a, v);
            res = res.max(v);
        }
        res
    }
}
