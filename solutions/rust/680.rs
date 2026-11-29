// 680. Valid Palindrome II
impl Solution {
    // 双指针向内收缩，遇到不等时尝试删左或删右（各走一次纯回文判断）
    pub fn valid_palindrome(s: String) -> bool {
        let v: Vec<char> = s.chars().collect();
        Self::dfs(&v, 0, v.len() as i32 - 1, 0)
    }

    fn dfs(s: &[char], l: i32, r: i32, cnt: i32) -> bool {
        let mut l = l;
        let mut r = r;
        while l < r && s[l as usize] == s[r as usize] {
            l += 1;
            r -= 1;
        }
        if l >= r {
            return true;
        }
        if cnt > 0 {
            return false;
        }
        Self::dfs(s, l + 1, r, 1) || Self::dfs(s, l, r - 1, 1)
    }
}
