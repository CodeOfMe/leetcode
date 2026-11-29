// 720. Longest Word in Dictionary
use std::collections::HashSet;

impl Solution {
    // 给定字符串列表，找出由列表中的有效前缀组成的最长字符串。
    // 按 (-长度, 字典序) 排序后，检查每个词的所有真前缀是否都在集合中。
    pub fn longest_word(mut words: Vec<String>) -> String {
        words.sort_by(|a, b| {
            if a.len() != b.len() {
                b.len().cmp(&a.len()) // 长度降序
            } else {
                a.cmp(b) // 字典序升序
            }
        });

        // 排序后再借用 words 构造集合，避免借用冲突
        let word_set: HashSet<&str> = words.iter().map(|s| s.as_str()).collect();

        for w in &words {
            let mut ok = true;
            // 检查 w 的所有真前缀是否都在集合中
            for i in 1..w.len() {
                if !word_set.contains(&w[..i]) {
                    ok = false;
                    break;
                }
            }
            if ok {
                return w.clone();
            }
        }
        String::new()
    }
}
