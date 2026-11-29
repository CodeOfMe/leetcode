// 745. Prefix and Suffix Search
use std::collections::{HashMap, HashSet};

// 为每个单词记录它所有前缀与后缀对应的单词集合，以及单词到索引的映射。
// f(prefix,suffix) 取前缀集合与后缀集合的交集，返回其中最大的索引（无则 -1）。
struct WordFilter {
    prefixes: HashMap<String, HashSet<String>>,
    suffixes: HashMap<String, HashSet<String>>,
    index_map: HashMap<String, i32>,
}

impl WordFilter {
    fn new(words: Vec<String>) -> Self {
        let mut prefixes: HashMap<String, HashSet<String>> = HashMap::new();
        let mut suffixes: HashMap<String, HashSet<String>> = HashMap::new();
        let mut index_map: HashMap<String, i32> = HashMap::new();
        for (i, w) in words.iter().enumerate() {
            index_map.insert(w.clone(), i as i32); // 记录每个单词的索引
            prefixes.entry(String::new()).or_default().insert(w.clone());
            suffixes.entry(String::new()).or_default().insert(w.clone());
            let n = w.len();
            for k in 1..=n {
                prefixes.entry(w[..k].to_string()).or_default().insert(w.clone());        // 每个前缀
                suffixes.entry(w[n - k..].to_string()).or_default().insert(w.clone());    // 每个后缀
            }
        }
        WordFilter { prefixes, suffixes, index_map }
    }

    fn f(&self, prefix: String, suffix: String) -> i32 {
        let ps = match self.prefixes.get(&prefix) { Some(s) => s, None => return -1 };
        let ss = match self.suffixes.get(&suffix) { Some(s) => s, None => return -1 };
        let mut best = -1;
        for c in ps {
            if ss.contains(c) {
                if let Some(&idx) = self.index_map.get(c) {
                    if idx > best { best = idx; }
                }
            }
        }
        best
    }
}
