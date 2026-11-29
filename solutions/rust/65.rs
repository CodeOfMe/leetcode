// 65. Valid Number
impl Solution {
    pub fn is_number(s: String) -> bool {
        // 首尾去空格后逐字符检查（只认小写 e）
        let s = s.trim();
        let bytes = s.as_bytes();
        let (mut point_seen, mut e_seen, mut number_seen, mut number_after_e) =
            (false, false, false, true);
        for i in 0..bytes.len() {
            let c = bytes[i];
            if c >= b'0' && c <= b'9' {
                number_seen = true;
                number_after_e = true;
            } else if c == b'.' {
                if e_seen || point_seen {
                    return false;
                }
                point_seen = true;
            } else if c == b'e' {
                if e_seen || !number_seen {
                    return false;
                }
                number_after_e = false;
                e_seen = true;
            } else if c == b'-' || c == b'+' {
                if i != 0 && bytes[i - 1] != b'e' {
                    return false;
                }
            } else {
                return false;
            }
        }
        number_seen && number_after_e
    }
}
