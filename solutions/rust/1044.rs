// 1044. Longest Duplicate Substring
use std::collections::HashSet;

impl Solution {
    // 二分长度 + 滚动哈希（Rabin-Karp），与 Python 思路一致。
    // Python 用 mod 2^63-1；这里用 u64 自然溢出（mod 2^64）等价写法，
    // 用 wrapping_* 显式表达溢出语义。
    fn test(a: &[u8], l: usize) -> Option<usize> {
        let mut p: u64 = 1; // 26^L
        for _ in 0..l {
            p = p.wrapping_mul(26);
        }
        let mut cur: u64 = 0;
        for i in 0..l {
            cur = cur.wrapping_mul(26).wrapping_add(a[i] as u64);
        }
        let mut seen: HashSet<u64> = HashSet::new();
        seen.insert(cur);
        for i in l..a.len() {
            let add = (a[i] as u64).wrapping_sub(a[i - l] as u64).wrapping_mul(p);
            cur = cur.wrapping_mul(26).wrapping_add(add);
            if !seen.insert(cur) {
                return Some(i - l + 1);
            }
        }
        None
    }

    pub fn longest_dup_substring(s: String) -> String {
        let a = s.as_bytes();
        let n = a.len();
        let (mut res, mut lo, mut hi) = (0usize, 0usize, n);
        while lo < hi {
            let mi = (lo + hi + 1) / 2;
            if let Some(pos) = Self::test(a, mi) {
                lo = mi;
                res = pos;
            } else {
                hi = mi - 1;
            }
        }
        s[res..res + lo].to_string()
    }
}
