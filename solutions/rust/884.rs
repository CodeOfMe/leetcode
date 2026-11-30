// 884. Uncommon Words from Two Sentences
use std::collections::HashMap;

impl Solution {
    pub fn uncommon_from_sentences(s1: String, s2: String) -> Vec<String> {
        // 统计每句的词频
        let mut c1: HashMap<String, i32> = HashMap::new();
        let mut c2: HashMap<String, i32> = HashMap::new();
        for w in s1.split_whitespace() {
            *c1.entry(w.to_string()).or_insert(0) += 1;
        }
        for w in s2.split_whitespace() {
            *c2.entry(w.to_string()).or_insert(0) += 1;
        }

        let mut res: Vec<String> = Vec::new();
        // 只在 s1 出现一次且不在 s2
        for (w, c) in c1.iter() {
            if *c == 1 && !c2.contains_key(w) {
                res.push(w.clone());
            }
        }
        // 只在 s2 出现一次且不在 s1
        for (w, c) in c2.iter() {
            if *c == 1 && !c1.contains_key(w) {
                res.push(w.clone());
            }
        }
        res
    }
}
