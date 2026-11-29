// 1234. Balanced String
impl Solution {
    fn idx(c: u8) -> usize {
        match c { b'Q' => 0, b'W' => 1, b'E' => 2, _ => 3 }
    }
    pub fn balanced_string(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut total = [0i32; 4];
        for i in 0..n { total[Self::idx(b[i])] += 1; }
        let mut cnt = [0i32; 4];
        for c in 0..4 { let v = total[c] - (n as i32) / 4; cnt[c] = if v > 0 { v } else { 0 }; }
        let mut res = n as i32;
        let mut i = 0usize;
        for j in 0..n {
            cnt[Self::idx(b[j])] -= 1;
            while i < n && cnt[Self::idx(b[i])] < 0 { cnt[Self::idx(b[i])] += 1; i += 1; }
            if cnt[0] <= 0 && cnt[1] <= 0 && cnt[2] <= 0 && cnt[3] <= 0 {
                res = res.min((j - i + 1) as i32);
            }
        }
        res
    }
}
