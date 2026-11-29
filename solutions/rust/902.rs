// 902. Numbers At Most N Given Digit Set
impl Solution {
    pub fn at_most_n_given_digit_set(d: Vec<String>, n: i32) -> i32 {
        let s = n.to_string();
        let l = s.len();
        let dd = d.len() as i64;
        let ipow = |base: i64, exp: usize| -> i64 {
            let mut r = 1i64;
            for _ in 0..exp { r *= base; }
            r
        };
        let mut cnt: i64 = 0;
        // 位数严格小于 N 的组合：|D|^i
        for i in 1..l {
            cnt += ipow(dd, i);
        }
        let bytes = s.as_bytes();
        for i in 0..l {
            // D 中比 s[i] 小的数字个数
            let less = d.iter().filter(|x| x.as_bytes()[0] < bytes[i]).count() as i64;
            cnt += less * ipow(dd, l - i - 1);
            let in_d = d.iter().any(|x| x.as_bytes()[0] == bytes[i]);
            if !in_d {
                break; // 该位无法匹配则停止
            }
            if i == l - 1 {
                cnt += 1; // 完全等于 N
            }
        }
        cnt as i32
    }
}
