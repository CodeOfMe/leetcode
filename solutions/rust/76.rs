// 76. Minimum Window Substring
use std::collections::HashMap;

impl Solution {
    // 忠实还原 Python 思路：先扩张右端直到覆盖 t 的全部不同字符，
    // 再滑动窗口收缩左端，记录最小覆盖子串。
    pub fn min_window(s: String, t: String) -> String {
        let s = s.as_bytes();
        let t = t.as_bytes();
        let n = s.len();
        let mut cnt_s: HashMap<u8, i32> = HashMap::new();
        let mut cnt_t: HashMap<u8, i32> = HashMap::new();
        for &c in t {
            *cnt_t.entry(c).or_insert(0) += 1;
        }
        let distinct = cnt_t.len();
        let mut left = 0i32;
        let mut r: i32 = -1;
        let mut l = 0usize;
        let mut L = 0usize;
        let mut R = 0usize;
        // 扩张右端直到覆盖 t 的全部不同字符
        while left < distinct as i32 {
            r += 1;
            if r >= n as i32 {
                return String::new();
            }
            let c = s[r as usize];
            *cnt_s.entry(c).or_insert(0) += 1;
            if let (Some(&need), Some(&have)) = (cnt_t.get(&c), cnt_s.get(&c)) {
                if have == need {
                    left += 1;
                }
            }
        }
        R = r as usize;
        *cnt_s.entry(s[r as usize]).or_insert(0) -= 1;
        // 滑动窗口寻找最小覆盖子串的右边界
        while l < r as usize && (r as usize) < n {
            *cnt_s.entry(s[r as usize]).or_insert(0) += 1;
            loop {
                let c = s[l];
                match cnt_t.get(&c) {
                    Some(&need) if cnt_s[&c] <= need => break,
                    _ => {
                        *cnt_s.entry(c).or_insert(0) -= 1;
                        l += 1;
                    }
                }
            }
            if (r as usize) - l < R - L {
                L = l;
                R = r as usize;
            }
            r += 1;
        }
        String::from_utf8_lossy(&s[L..=R]).into_owned()
    }
}
