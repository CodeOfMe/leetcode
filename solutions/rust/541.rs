// 541. Reverse String II
impl Solution {
    // 忠实移植 Python：每 2k 个字符一段，反转段内前 k 个字符（不足则全部反转）。
    pub fn reverse_str(s: String, k: i32) -> String {
        let mut bytes = s.into_bytes();
        let n = bytes.len();
        let k = k as usize;
        let mut i = 0usize;
        while i < n {
            let l = i;
            let mut r = if i + k <= n { i + k } else { n };
            if r > 0 { r -= 1; }
            let mut rr = r;
            let mut ll = l;
            while ll < rr {
                bytes.swap(ll, rr);
                ll += 1;
                if rr == 0 { break; }
                rr -= 1;
            }
            i += 2 * k;
        }
        String::from_utf8(bytes).unwrap()
    }
}
