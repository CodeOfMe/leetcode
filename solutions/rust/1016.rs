// 1016. Binary String With Substrings Representing 1 To N
use std::collections::HashSet;

impl Solution {
    // 收集 S 所有子串的二进制值（落在 [1,N] 内），再检查 1..=N 是否全部出现。
    // 子串值随延长单调增，超过 N 即停止，与 Python 的集合差集思路等价。
    pub fn query_string(s: String, n: i32) -> bool {
        let b = s.as_bytes();
        let l = b.len();
        let mut seen: HashSet<i64> = HashSet::new();
        for i in 0..l {
            let mut v: i64 = 0;
            for j in i..l {
                v = v * 2 + (b[j] - b'0') as i64;
                if v > n as i64 {
                    break;
                }
                if v >= 1 {
                    seen.insert(v);
                }
            }
        }
        for t in 1..=n as i64 {
            if !seen.contains(&t) {
                return false;
            }
        }
        true
    }
}
