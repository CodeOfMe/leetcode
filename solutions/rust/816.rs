// 816. Ambiguous Coordinates
use std::collections::HashSet;

impl Solution {
    // 合法整数：长度为 1，或长度大于 1 且首位不是 '0'
    fn proper_int(s: &str) -> bool {
        (s.len() > 1 && s.as_bytes()[0] != b'0') || s.len() == 1
    }
    // 合法小数：末位不是 '.' 或 '0'，且整数部分（前 i 个字符）是合法整数
    fn proper_float(s: &str, i: usize) -> bool {
        let last = s.as_bytes()[s.len() - 1];
        last != b'.' && last != b'0' && Self::proper_int(&s[..i])
    }

    pub fn ambiguous_coordinates(s: String) -> Vec<String> {
        let s = &s[1..s.len() - 1]; // 去掉首尾括号
        let mut res: HashSet<String> = HashSet::new();
        for i in 0..s.len() {
            let n1 = &s[..i + 1];
            let n2 = &s[i + 1..];
            let p1 = Self::proper_int(n1);
            let p2 = Self::proper_int(n2);
            if p1 && p2 {
                res.insert(format!("({}, {})", n1, n2));
            }
            for j in 0..n1.len() {
                for k in 0..n2.len() {
                    let n1f = format!("{}.{}", &n1[..j + 1], &n1[j + 1..]);
                    let n2f = format!("{}.{}", &n2[..k + 1], &n2[k + 1..]);
                    let p1f = Self::proper_float(&n1f, j + 1);
                    let p2f = Self::proper_float(&n2f, k + 1);
                    if p1f && p2f {
                        res.insert(format!("({}, {})", n1f, n2f));
                    }
                    if p1f && p2 {
                        res.insert(format!("({}, {})", n1f, n2));
                    }
                    if p1 && p2f {
                        res.insert(format!("({}, {})", n1, n2f));
                    }
                }
            }
        }
        res.into_iter().collect()
    }
}
