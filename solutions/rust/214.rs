// 214. Shortest Palindrome
impl Solution {
    pub fn shortest_palindrome(s: String) -> String {
        let b = s.as_bytes();
        let n = b.len();
        let mut pre: Vec<u8> = Vec::new();
        // Python: for i in range(1, len(s)//2 + 2)
        let max_i = n / 2 + 1;
        for i in 1..=max_i {
            let plen = if i < n { i } else { n }; // len(s[:i]) = min(i, n)
            // s[:i][::-1][j] = s[plen-1-j]
            // 分支1: s[i-1:].startswith(s[:i][::-1])
            let mut ok = false;
            let pos = i as i64 - 1;
            if pos >= 0 && (n as i64 - pos) >= plen as i64 {
                let pos = pos as usize;
                ok = true;
                for j in 0..plen {
                    if b[pos + j] != b[plen - 1 - j] { ok = false; break; }
                }
            }
            if ok {
                pre = Self::rev_suffix(b, 2 * i as i64 - 1);
            } else {
                ok = false;
                let pos = i as i64;
                if (n as i64 - pos) >= plen as i64 {
                    let pos = pos as usize;
                    ok = true;
                    for j in 0..plen {
                        if b[pos + j] != b[plen - 1 - j] { ok = false; break; }
                    }
                }
                if ok {
                    pre = Self::rev_suffix(b, 2 * i as i64);
                }
            }
        }
        let mut res = pre;
        res.extend_from_slice(b);
        String::from_utf8(res).unwrap()
    }

    // 模拟 s[k:][::-1]，k 越界返回空 vec
    fn rev_suffix(b: &[u8], k: i64) -> Vec<u8> {
        let n = b.len() as i64;
        if k >= n {
            return Vec::new();
        }
        let mut out = Vec::new();
        let mut t = n - 1;
        while t >= k {
            out.push(b[t as usize]);
            t -= 1;
        }
        out
    }
}
