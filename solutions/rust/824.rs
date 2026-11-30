// 824. Goat Latin
impl Solution {
    fn is_vowel(c: char) -> bool {
        matches!(c.to_ascii_lowercase(), 'a' | 'e' | 'i' | 'o' | 'u')
    }

    // 按空格分词：元音开头保留原词，辅音开头把首字母移到末尾；再加 "ma" 再加 (i+2) 个 'a'，空格连接。
    pub fn to_goat_latin(s: String) -> String {
        let words: Vec<&str> = s.split(' ').filter(|w| !w.is_empty()).collect();
        let mut parts: Vec<String> = Vec::new();
        for (i, w) in words.iter().enumerate() {
            let mut t = String::new();
            let first = w.chars().next().unwrap();
            if Self::is_vowel(first) {
                t.push_str(w);
            } else {
                t.push_str(&w[1..]);
                t.push(first);
            }
            t.push_str("ma");
            for _ in 0..(i + 2) {
                t.push('a');
            }
            parts.push(t);
        }
        parts.join(" ")
    }
}
