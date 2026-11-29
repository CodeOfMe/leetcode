// 833. Find And Replace in String
use std::collections::HashMap;

impl Solution {
    pub fn find_replace_string(s: String, indices: Vec<i32>, sources: Vec<String>, targets: Vec<String>) -> String {
        let bytes = s.as_bytes();
        let n = bytes.len();
        // dic: 起始位置 -> (源串, 目标串)
        let mut dic: HashMap<usize, (String, String)> = HashMap::new();
        for i in 0..sources.len() {
            let pos = indices[i] as usize;
            if pos < n && s[pos..].starts_with(&sources[i]) {
                dic.insert(pos, (sources[i].clone(), targets[i].clone()));
            }
        }
        let mut res = String::new();
        let mut j = 0usize;
        while j < n {
            if let Some((src, tgt)) = dic.get(&j) {
                res.push_str(tgt);          // 拼接目标串
                j += src.len();             // 跳过源串
            } else {
                res.push(bytes[j] as char);
                j += 1;
            }
        }
        res
    }
}
