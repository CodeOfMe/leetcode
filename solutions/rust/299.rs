// 299. Bulls and Cows
impl Solution {
    pub fn get_hint(secret: String, guess: String) -> String {
        // 用两个计数器分别记录 secret/guess 中未匹配的数字，一次遍历统计 bulls 与 cows
        let s = secret.as_bytes();
        let g = guess.as_bytes();
        let (mut cnt_s, mut cnt_g) = ([0i32; 10], [0i32; 10]);
        let (mut a, mut b) = (0, 0);
        for i in 0..s.len() {
            let ds = (s[i] - b'0') as usize;
            let dg = (g[i] - b'0') as usize;
            if ds == dg {
                a += 1;
                continue;
            }
            if cnt_s[dg] > 0 {
                b += 1;
                cnt_s[dg] -= 1;
                cnt_g[dg] += 1;
            }
            if cnt_g[ds] > 0 {
                b += 1;
                cnt_g[ds] -= 1;
                cnt_s[ds] += 1;
            }
        }
        format!("{}A{}B", a, b)
    }
}
