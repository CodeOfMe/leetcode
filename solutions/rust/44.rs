// 44. Wildcard Matching
impl Solution {
    pub fn is_match(s: String, p: String) -> bool {
        // 贪心双指针 + 星号回溯。'?' 匹配单个字符，'*' 匹配任意长度子串。
        let s = s.into_bytes();
        let p = p.into_bytes();
        let (mut sp, mut pp, mut match_i) = (0usize, 0usize, 0usize);
        let mut star: i64 = -1; // 记录最近一个 '*' 的位置
        while sp < s.len() {
            if pp < p.len() && (s[sp] == p[pp] || p[pp] == b'?') {
                sp += 1;
                pp += 1;
            } else if pp < p.len() && p[pp] == b'*' {
                star = pp as i64;
                match_i = sp;
                pp += 1;
            } else if star != -1 {
                pp = (star + 1) as usize;
                match_i += 1;
                sp = match_i;
            } else {
                return false;
            }
        }
        while pp < p.len() && p[pp] == b'*' {
            pp += 1;
        }
        pp == p.len()
    }
}
