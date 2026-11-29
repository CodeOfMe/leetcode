// 151. 翻转字符串里的单词
impl Solution {
    pub fn reverse_words(s: String) -> String {
        // 按空白分割, 反转后以单个空格连接
        s.split_whitespace().rev().collect::<Vec<&str>>().join(" ")
    }
}
