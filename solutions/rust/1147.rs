// 1147. Longest Chunked Palindrome Decomposition
impl Solution {
    pub fn longest_decomposition(s: String) -> i32 {
        let chars: Vec<char> = s.chars().collect();
        let n = chars.len();
        let mut res = 0i32;
        let mut l = String::new();
        let mut r = String::new(); // 左右子串
        for i in 0..n {
            l.push(chars[i]);                       // l += i
            r.insert(0, chars[n - 1 - i]);          // r = j + r（j 来自 reversed(S)）
            if l == r {                             // 找到回文分割点
                res += 1;
                l.clear();
                r.clear();                          // 清空，准备下次比较
            }
        }
        res
    }
}
