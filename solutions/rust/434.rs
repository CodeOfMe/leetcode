// 434. 字符串中的单词个数
// 统计由空格分隔的单词个数，等价于 Python 的 len(s.split())
impl Solution {
    pub fn count_segments(s: String) -> i32 {
        let mut res = 0;
        let mut in_word = false;
        for c in s.chars() {
            if c == ' ' {
                in_word = false;
            } else if !in_word {
                in_word = true;
                res += 1;
            }
        }
        res
    }
}
