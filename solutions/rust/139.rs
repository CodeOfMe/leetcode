// 139. Word Break
use std::collections::HashSet;

impl Solution {
    // 判断给定字符串 s 是否能使用 wordDict 中的单词拼接而成
    pub fn word_break(s: String, word_dict: Vec<String>) -> bool {
        // 初始化右边界列表和单词集合
        let mut rightmosts: Vec<usize> = vec![0];
        let words: HashSet<&str> = word_dict.iter().map(|w| w.as_str()).collect();
        let chars: Vec<char> = s.chars().collect();
        let n = chars.len();

        // 遍历字符串 s 的每一个可能的结束位置 i
        for i in 1..=n {
            // 对于当前结束位置 i，检查之前所有右边界位置 last_index
            // 注意：rightmosts 在循环中会被 push，需要按当前长度快照遍历
            let snapshot_len = rightmosts.len();
            for idx in 0..snapshot_len {
                let last_index = rightmosts[idx];
                // 若子串 s[last_index:i] 在单词集合中，则更新右边界列表
                let sub: String = chars[last_index..i].iter().collect();
                if words.contains(sub.as_str()) {
                    rightmosts.push(i);
                    if i == n {
                        return true; // 已到达字符串末尾
                    }
                    break;
                }
            }
        }
        // 未找到满足条件的分割方式
        false
    }
}
