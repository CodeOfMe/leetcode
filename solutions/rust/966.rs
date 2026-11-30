// 966. 元音拼写检查器 (Vowel Spellchecker)
use std::collections::{HashMap, HashSet};

impl Solution {
    // 转小写并把元音替换为 '*'
    fn vowel(s: &str) -> String {
        s.to_lowercase()
            .chars()
            .map(|c| if "aeiou".contains(c) { '*' } else { c })
            .collect()
    }

    // 对每个查询返回最接近的正确拼写
    pub fn spellchecker(wordlist: Vec<String>, queries: Vec<String>) -> Vec<String> {
        // 原始单词集合
        let st: HashSet<String> = wordlist.iter().cloned().collect();
        // cap: 小写 -> 原词；vow: 去元音 -> 原词（保留首个）
        let mut cap: HashMap<String, String> = HashMap::new();
        let mut vow: HashMap<String, String> = HashMap::new();
        for w in &wordlist {
            let nc = w.to_lowercase();
            let nv = Self::vowel(w);
            cap.entry(nc).or_insert_with(|| w.clone());
            vow.entry(nv).or_insert_with(|| w.clone());
        }

        queries.iter().map(|w| {
            if st.contains(w) {
                w.clone()                          // 精确匹配
            } else if let Some(v) = cap.get(&w.to_lowercase()) {
                v.clone()                          // 大小写匹配
            } else if let Some(v) = vow.get(&Self::vowel(w)) {
                v.clone()                          // 元音匹配
            } else {
                String::new()                      // 未找到
            }
        }).collect()
    }
}
