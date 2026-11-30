// 345. Reverse Vowels of a String
impl Solution {
    fn is_vowel(c: char) -> bool {
        matches!(c, 'a' | 'e' | 'i' | 'o' | 'u' | 'A' | 'E' | 'I' | 'O' | 'U')
    }

    // 只翻转字符串中元音字母的相对顺序
    pub fn reverse_vowels(s: String) -> String {
        // 收集所有元音到 r
        let mut r: Vec<char> = s.chars().filter(|c| Self::is_vowel(*c)).collect();
        // 遇到元音则从 r 末尾弹出替换（栈式），非元音保持
        let mut out = String::new();
        for c in s.chars() {
            if Self::is_vowel(c) {
                out.push(r.pop().unwrap());
            } else {
                out.push(c);
            }
        }
        out
    }
}
