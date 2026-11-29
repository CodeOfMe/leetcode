// 1163. Last Substring in Lexicographical Order
impl Solution {
    pub fn last_substring(s: String) -> String {
        // 忠实还原 Python：对所有后缀取字典序最大者。
        // 最大后缀首字符必为全局最大字符，只在等于该字符的位置比较后缀。
        let b = s.as_bytes();
        let maxc = *b.iter().max().unwrap();
        let mut best = 0usize;
        for i in 1..b.len() {
            if b[i] == maxc && &b[i..] > &b[best..] {
                best = i;
            }
        }
        s[best..].to_string()
    }
}
