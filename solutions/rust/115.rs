// 115. Distinct Subsequences
use std::collections::HashMap;

impl Solution {
    // 统计 s 的子序列中等于 t 的个数。dp[i] 表示 t[0..i] 当前匹配方案数。
    pub fn num_distinct(s: String, t: String) -> i32 {
        let (sb, tb) = (s.as_bytes(), t.as_bytes());
        let chars: std::collections::HashSet<u8> = tb.iter().cloned().collect();
        let mut index: HashMap<u8, Vec<usize>> = HashMap::new();
        for (i, &c) in tb.iter().enumerate() {
            index.entry(c).or_default().push(i);
        }
        let mut dp = vec![0i32; tb.len()];
        for &c in sb.iter() {
            if chars.contains(&c) {
                // 按索引升序更新 t 中所有等于 c 的位置
                if let Some(list) = index.get(&c) {
                    for &i in list {
                        dp[i] += if i > 0 { dp[i - 1] } else { 1 };
                    }
                }
            }
        }
        if tb.is_empty() { 0 } else { dp[tb.len() - 1] }
    }
}
