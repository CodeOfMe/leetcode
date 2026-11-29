// 696. Count Binary Substrings
impl Solution {
    // 把字符串切成连续相同字符的段，累加相邻段长度的较小值
    pub fn count_binary_substrings(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut ans = 0;
        let mut prev = 0;
        let mut cur = 1;
        let mut i = 1;
        loop {
            if i < n && b[i] == b[i - 1] {
                cur += 1;
            } else {
                ans += prev.min(cur);
                if i == n {
                    break;
                }
                prev = cur;
                cur = 1;
            }
            i += 1;
        }
        ans
    }
}
