// 49. Group Anagrams
use std::collections::HashMap;

impl Solution {
    pub fn group_anagrams(strs: Vec<String>) -> Vec<Vec<String>> {
        // 用排序后的字符串作为分组键，与原 Python 的 ''.join(sorted(s)) 一致
        let mut dic: HashMap<String, Vec<String>> = HashMap::new();
        for s in strs {
            let mut v: Vec<char> = s.chars().collect();
            v.sort_unstable();
            let key: String = v.into_iter().collect();
            dic.entry(key).or_default().push(s);
        }
        dic.into_values().collect()
    }
}
