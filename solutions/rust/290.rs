// 290. Word Pattern
use std::collections::HashMap;

impl Solution {
    pub fn word_pattern(pattern: String, s: String) -> bool {
        // 按空白切分出单词
        let words: Vec<&str> = s.split_whitespace().collect();
        let pat: Vec<char> = pattern.chars().collect();

        // 单词数与模式长度必须相等
        if words.len() != pat.len() {
            return false;
        }

        // 维护 word -> pattern 字符 的双射映射
        let mut dic: HashMap<&str, char> = HashMap::new();
        for (i, word) in words.iter().enumerate() {
            let p0 = pat[i];
            let val_used = dic.values().any(|&v| v == p0);
            match dic.get(word) {
                None if !val_used => {
                    dic.insert(word, p0);
                }
                Some(&v) if v == p0 => {}
                _ => return false,
            }
        }
        true
    }
}
