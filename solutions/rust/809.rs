// 809. Expressive Words
impl Solution {
    pub fn expressive_words(s: String, words: Vec<String>) -> i32 {
        let sb = s.as_bytes();
        if sb.is_empty() {
            return 0;
        }
        // guide: S 的游程编码 (字符, 连续个数)
        let mut guide: Vec<(u8, i32)> = Vec::new();
        let n = sb.len();
        let mut i = 0usize;
        let mut j = 0usize;
        while i < n {
            while j + 1 < n && sb[j + 1] == sb[j] {
                j += 1;
            }
            guide.push((sb[i], (j - i + 1) as i32));
            i = j + 1;
            j = j + 1;
        }
        let mut res = 0;
        for word in &words {
            let w = word.as_bytes();
            let m = w.len();
            let (mut i, mut j, mut g) = (0usize, 0usize, 0usize);
            while i < m {
                while j + 1 < m && w[j + 1] == w[j] {
                    j += 1;
                }
                let wcnt = (j - i + 1) as i32;
                if guide[g].0 != w[i]
                    || (guide[g].1 == 2 && wcnt == 1)
                    || guide[g].1 < wcnt
                {
                    break;
                }
                i = j + 1;
                j = j + 1;
                g += 1;
            }
            if g == guide.len() {
                res += 1;
            }
        }
        res
    }
}
