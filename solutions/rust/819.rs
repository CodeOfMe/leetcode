// 819. Most Common Word
use std::collections::{HashMap, HashSet};

impl Solution {
    // 用正则 \w+ 提取单词（字母/数字/下划线），转小写后统计非禁用词的最高频词
    pub fn most_common_word(paragraph: String, banned: Vec<String>) -> String {
        let banned_set: HashSet<String> = banned.into_iter().collect();
        let mut dic: HashMap<String, i32> = HashMap::new();
        let mut mx0 = 0i32;
        let mut mx1 = String::new();

        // 逐字符扫描，提取 \w+ 形式的单词并转小写
        let bytes = paragraph.as_bytes();
        let n = bytes.len();
        let mut i = 0usize;
        while i < n {
            let is_word = |c: u8| -> bool {
                (c >= b'a' && c <= b'z') || (c >= b'A' && c <= b'Z')
                    || (c >= b'0' && c <= b'9') || c == b'_'
            };
            if !is_word(bytes[i]) {
                i += 1;
                continue;
            }
            let mut w = String::new();
            while i < n && is_word(bytes[i]) {
                let mut c = bytes[i];
                if c >= b'A' && c <= b'Z' {
                    c = c - b'A' + b'a';
                }
                w.push(c as char);
                i += 1;
            }
            if banned_set.contains(&w) {
                continue;
            }
            let cnt = dic.entry(w.clone()).or_insert(0);
            *cnt += 1;
            if *cnt > mx0 {
                mx0 = *cnt;
            }
            if mx0 == *cnt {
                mx1 = w;
            }
        }
        mx1
    }
}
