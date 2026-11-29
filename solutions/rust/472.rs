// 472. Concatenated Words
use std::collections::HashSet;

impl Solution {
    // 递归检查 w 能否由集合 st 中的其它单词拼接而成（忠实还原 Python 的 check）
    fn check(w: &str, st: &HashSet<String>) -> bool {
        if st.contains(w) {
            return true;
        }
        for i in 1..w.len() {
            if st.contains(&w[..i]) && Self::check(&w[i..], st) {
                return true;
            }
        }
        false
    }

    pub fn find_all_concatenated_words_in_a_dict(words: Vec<String>) -> Vec<String> {
        let mut w_set: HashSet<String> = words.iter().cloned().collect();
        let mut res = Vec::new();
        for w in &words {
            w_set.remove(w); // 移除当前单词
            if Self::check(w.as_str(), &w_set) {
                res.push(w.clone());
            }
            w_set.insert(w.clone()); // 加回集合
        }
        res
    }
}
