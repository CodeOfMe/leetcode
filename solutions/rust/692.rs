// 692. Top K Frequent Words
use std::collections::HashMap;

impl Solution {
    // 统计词频后按 (-频率, 字典序) 排序，取前 k 个
    pub fn top_k_frequent(words: Vec<String>, k: i32) -> Vec<String> {
        let mut cnt: HashMap<String, i32> = HashMap::new();
        for w in &words {
            *cnt.entry(w.clone()).or_insert(0) += 1;
        }
        let mut items: Vec<(String, i32)> = cnt.into_iter().collect();
        items.sort_by(|a, b| {
            if b.1 != a.1 {
                b.1.cmp(&a.1)
            } else {
                a.0.cmp(&b.0)
            }
        });
        items.into_iter().take(k as usize).map(|(w, _)| w).collect()
    }
}
