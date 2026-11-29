// 916. Word Subsets
impl Solution {
    pub fn word_subsets(a: Vec<String>, b: Vec<String>) -> Vec<String> {
        // 先求 B 中每个字母在所有单词里出现次数的最大值
        let mut need = [0i32; 26];
        for s in &b {
            let mut bc = [0i32; 26];
            for &c in s.as_bytes() { bc[(c - b'a') as usize] += 1; }
            for k in 0..26 { need[k] = need[k].max(bc[k]); }
        }
        let mut res: Vec<String> = Vec::new();
        for s in &a {
            let mut ac = [0i32; 26];
            for &c in s.as_bytes() { ac[(c - b'a') as usize] += 1; }
            let mut ok = true;
            for k in 0..26 {
                if ac[k] < need[k] { ok = false; break; }
            }
            if ok { res.push(s.clone()); }
        }
        res
    }
}
