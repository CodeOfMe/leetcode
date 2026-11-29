// 8. String to Integer (atoi)
impl Solution {
    pub fn my_atoi(s: String) -> i32 {
        let b = s.as_bytes();
        let mut i = 0;
        // 去掉前导空白 (lstrip)
        while i < b.len() && (b[i] == b' ' || b[i] == b'\t' || b[i] == b'\n'
            || b[i] == b'\r' || b[i] == b'\x0b' || b[i] == b'\x0c') {
            i += 1;
        }
        let mut sign: i64 = 1;
        if i < b.len() && (b[i] == b'+' || b[i] == b'-') {
            if b[i] == b'-' { sign = -1; }
            i += 1;
        }
        let mut val: i64 = 0;
        while i < b.len() && b[i].is_ascii_digit() {
            val = val * 10 + (b[i] - b'0') as i64;
            if sign == 1 && val > i32::MAX as i64 { return i32::MAX; }
            if sign == -1 && -val < i32::MIN as i64 { return i32::MIN; }
            i += 1;
        }
        (sign * val) as i32
    }
}
