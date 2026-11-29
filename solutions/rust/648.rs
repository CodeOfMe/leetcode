// 648. 替换单词
use std::collections::HashSet;

impl Solution {
    // 使用集合加速前缀查找，遍历每个单词寻找最短前缀替换
    pub fn replace_words(dictionary: Vec<String>, sentence: String) -> String {
        let s: HashSet<String> = dictionary.into_iter().collect();
        let mut words: Vec<String> = sentence.split_whitespace().map(|x| x.to_string()).collect();
        for j in 0..words.len() {
            let w = words[j].clone();
            // 检查每个前缀是否在词典中（按字符边界）
            let chars: Vec<char> = w.chars().collect();
            let n = chars.len();
            for i in 1..n {
                let pref: String = chars[..i].iter().collect();
                if s.contains(&pref) {
                    words[j] = pref;
                    break;
                }
            }
        }
        words.join(" ")
    }
}
