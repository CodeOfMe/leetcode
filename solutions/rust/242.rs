// 242. Valid Anagram
impl Solution {
    pub fn is_anagram(s: String, t: String) -> bool {
        // 直接比较排序后的字符串是否相等
        let mut a: Vec<char> = s.chars().collect();
        let mut b: Vec<char> = t.chars().collect();
        a.sort_unstable();
        b.sort_unstable();
        a == b
    }
}
