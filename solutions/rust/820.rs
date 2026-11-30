// 820. Short Encoding of Words
use std::collections::HashSet;

impl Solution {
    // 用集合去重，再删除每个单词的所有非空真后缀，最后求剩余单词长度+1 之和。
    pub fn minimum_length_encoding(words: Vec<String>) -> i32 {
        let mut s: HashSet<String> = words.iter().cloned().collect();
        for word in &words {
            let chars: Vec<char> = word.chars().collect();
            for i in 1..chars.len() {
                let suffix: String = chars[i..].iter().collect();
                s.remove(&suffix);
            }
        }
        let mut res = 0i32;
        for w in &s {
            res += w.chars().count() as i32 + 1;
        }
        res
    }
}
