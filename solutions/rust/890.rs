// 890. Find and Replace Pattern
use std::collections::HashMap;

impl Solution {
    pub fn find_and_replace_pattern(words: Vec<String>, pattern: String) -> Vec<String> {
        let mut res = Vec::new();
        let pat = pattern.as_bytes();
        for w in &words {
            let wc = w.as_bytes();
            let mut mp12: HashMap<u8, u8> = HashMap::new(); // 双向字符映射
            let mut mp21: HashMap<u8, u8> = HashMap::new();
            let mut match_ = true;
            for i in 0..pat.len() {
                let (c1, c2) = (wc[i], pat[i]);
                if (mp12.get(&c1).map_or(false, |&v| v != c2))
                    || (mp21.get(&c2).map_or(false, |&v| v != c1)) {
                    match_ = false; // 映射冲突
                    break;
                }
                mp12.insert(c1, c2);
                mp21.insert(c2, c1);
            }
            if match_ {
                res.push(w.clone());
            }
        }
        res
    }
}
