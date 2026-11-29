// 482. License Key Formatting
impl Solution {
    // 去掉 '-'，转大写并反转，再每 K 个字符插入 '-'，最后再反转回来
    pub fn license_key_formatting(s: String, k: i32) -> String {
        let k = k as usize;
        let mut t: Vec<u8> = s
            .bytes()
            .filter(|&c| c != b'-')
            .map(|c| if c >= b'a' && c <= b'z' { c - b'a' + b'A' } else { c })
            .collect();
        t.reverse(); // 对应 Python 的 [::-1]
        let mut out: Vec<u8> = Vec::new();
        let mut i = 0usize;
        while i < t.len() {
            if i != 0 {
                out.push(b'-');
            }
            let end = (i + k).min(t.len());
            out.extend_from_slice(&t[i..end]);
            i += k;
        }
        out.reverse();
        String::from_utf8(out).unwrap()
    }
}
