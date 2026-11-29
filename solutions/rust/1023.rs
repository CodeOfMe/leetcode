// 1023. Camelcase Matching
impl Solution {
    // 双指针：query 字符依次去匹配 pattern。
    // 匹配上就前进；没匹配上但是大写字母说明多了一个大写，标记为不可能。
    pub fn camel_match(queries: Vec<String>, pattern: String) -> Vec<bool> {
        let p = pattern.as_bytes();
        let plen = p.len();
        let mut res = Vec::with_capacity(queries.len());
        for w in &queries {
            let mut j = 0usize;
            for &c in w.as_bytes() {
                if j < plen && c == p[j] {
                    j += 1;
                } else if c >= b'A' && c <= b'Z' {
                    // 多余的大写字母，永不匹配
                    j = plen + 1;
                }
            }
            res.push(j == plen);
        }
        res
    }
}
