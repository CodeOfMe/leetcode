// 791. Custom Sort String
use std::collections::{HashMap, HashSet};

impl Solution {
    // 按 S 给出的顺序重排 T；T 中不在 S 里的字符任意顺序附加在末尾
    pub fn custom_sort_string(s: String, t: String) -> String {
        // 统计 T 中每个字符出现次数
        let mut c: HashMap<char, usize> = HashMap::new();
        for ch in t.chars() {
            *c.entry(ch).or_insert(0) += 1;
        }
        let tset: HashSet<char> = t.chars().collect();
        let sset: HashSet<char> = s.chars().collect();
        let mut used: HashSet<char> = HashSet::new();

        let mut res = String::new();
        // 按 S 中字符顺序输出（去重：同一字符只输出一次）
        for ch in s.chars() {
            if tset.contains(&ch) && !used.contains(&ch) {
                used.insert(ch);
                for _ in 0..c[&ch] {
                    res.push(ch);
                }
            }
        }
        // 附加 T 中未出现在 S 里的字符
        for &ch in &tset {
            if !sset.contains(&ch) {
                for _ in 0..c[&ch] {
                    res.push(ch);
                }
            }
        }
        res
    }
}
