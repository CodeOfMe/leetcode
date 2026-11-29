// 125. Valid Palindrome
impl Solution {
    // 只保留字母与数字并转小写后，判断是否回文
    pub fn is_palindrome(s: String) -> bool {
        let t: Vec<char> = s
            .chars()
            .filter(|c| c.is_alphanumeric())
            .map(|c| c.to_ascii_lowercase())
            .collect();
        let n = t.len();
        if n == 0 {
            return true;
        }
        for i in 0..n / 2 {
            if t[i] != t[n - 1 - i] {
                return false;
            }
        }
        true
    }
}
