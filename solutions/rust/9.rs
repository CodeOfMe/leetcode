// 9. Palindrome Number
impl Solution {
    pub fn is_palindrome(x: i32) -> bool {
        // 转成字符串，与反转后的字符串比较（负数含 '-' 自然不为回文）
        let s = x.to_string();
        let r: String = s.chars().rev().collect();
        s == r
    }
}
