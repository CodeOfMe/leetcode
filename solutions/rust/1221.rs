// 1221. Split a String in Balanced Strings
impl Solution {
    pub fn balanced_string_split(s: String) -> i32 {
        let mut res = 0;
        let mut cnt = 0;
        // 遍历输入字符串 s 中的每一个字符 c
        for c in s.bytes() {
            if c == b'L' {
                cnt += 1; // L 让平衡计数器 +1
            } else if c == b'R' {
                cnt -= 1; // R 让平衡计数器 -1
            }
            if cnt == 0 {
                res += 1; // 计数归零说明找到一个平衡子串
            }
        }
        res
    }
}
