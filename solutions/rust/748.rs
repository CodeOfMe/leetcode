// 748. Shortest Completing Word
impl Solution {
    pub fn shortest_completing_word(license_plate: String, words: Vec<String>) -> String {
        // 统计 license_plate 的小写字母频率（过滤非字母）
        let mut need = [0i32; 26];
        for c in license_plate.chars() {
            if c.is_ascii_alphabetic() {
                need[(c.to_ascii_lowercase() as u8 - b'a') as usize] += 1;
            }
        }

        let mut best = String::new();
        let mut best_len = usize::MAX;
        for word in &words {
            let mut cnt = [0i32; 26];
            for c in word.chars() {
                if c.is_ascii_alphabetic() {
                    cnt[(c.to_ascii_lowercase() as u8 - b'a') as usize] += 1;
                }
            }
            // 判断 cnt 是否覆盖 need 中所有字母且数量足够
            let ok = (0..26).all(|i| need[i] <= cnt[i]);
            if ok && word.len() < best_len {
                best = word.clone();
                best_len = word.len();
            }
        }
        best
    }
}
