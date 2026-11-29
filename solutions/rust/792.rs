// 792. Number of Matching Subsequences
impl Solution {
    // 检查 word 是否是 s 的子序列：在 s 中从前往后依次查找每个字符
    fn check_subsequence(s: &str, word: &str) -> bool {
        let mut idx = 0usize;
        for ch in word.chars() {
            match s[idx..].find(ch) {
                Some(pos) => idx += pos + 1, // 从当前 idx 起查找该字符
                None => return false,        // 找不到则不是子序列
            }
        }
        true
    }

    // 统计 words 中有多少字符串是 S 的子序列
    pub fn num_matching_subseq(s: String, words: Vec<String>) -> i32 {
        let mut total = 0;
        for w in &words {
            if Self::check_subsequence(&s, w) {
                total += 1;
            }
        }
        total
    }
}
