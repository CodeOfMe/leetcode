// 647. 回文子串
impl Solution {
    // 中心扩展法：以单字符和两字符间隙为中心向两边扩散计数
    pub fn count_substrings(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut res = 0i32;
        for k in 0..n {
            // 以单个字符为中心
            let (mut i, mut j) = (k as i64, k as i64);
            while i >= 0 && (j as usize) < n {
                if b[i as usize] == b[j as usize] {
                    res += 1;
                } else {
                    break;
                }
                i -= 1;
                j += 1;
            }
            // 以两个字符之间的空隙为中心
            let (mut i, mut j) = (k as i64, k as i64 + 1);
            while i >= 0 && (j as usize) < n {
                if b[i as usize] == b[j as usize] {
                    res += 1;
                } else {
                    break;
                }
                i -= 1;
                j += 1;
            }
        }
        res
    }
}
