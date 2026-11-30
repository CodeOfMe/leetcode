// 1002. Find Common Characters
impl Solution {
    pub fn common_chars(words: Vec<String>) -> Vec<String> {
        // min_cnt[k] = 该字母在所有字符串中的最小出现次数；seen_cnt[k] = 出现该字母的字符串数量
        let mut min_cnt = [i32::MAX; 26];
        let mut seen_cnt = [0i32; 26];

        for w in &words {
            let mut freq = [0i32; 26];
            for &ch in w.as_bytes() {
                freq[(ch - b'a') as usize] += 1;
            }
            for k in 0..26 {
                if freq[k] > 0 {
                    min_cnt[k] = min_cnt[k].min(freq[k]); // 更新最小出现次数
                    seen_cnt[k] += 1;                     // 记录出现过的字符串数
                }
            }
        }

        let mut res: Vec<String> = Vec::new();
        if !words.is_empty() {
            for k in 0..26 {
                if seen_cnt[k] == words.len() as i32 {
                    // 只出现在所有字符串中的字母，按最小频次加入结果
                    for _ in 0..min_cnt[k] {
                        res.push(((b'a' + k as u8) as char).to_string());
                    }
                }
            }
        }
        res
    }
}
