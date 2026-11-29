// 12. Integer to Roman
impl Solution {
    // 按 Python 题解思路：逐位（千/百/十/个）拼接，用「末两位」判断处理特殊组合
    pub fn int_to_roman(num: i32) -> String {
        let mut s = String::new();
        let tail_is = |s: &String, eq: &str| -> bool {
            let n = s.len();
            n >= 2 && &s[n - 2..] == eq
        };
        let rep = |s: &mut String, c: char, k: i32| {
            for _ in 0..k { s.push(c); }
        };

        rep(&mut s, 'M', num / 1000);                                   // 千位
        if num % 1000 >= 900 { s.push_str("CM"); } else { rep(&mut s, 'D', (num % 1000) / 500); }
        if num % 500 >= 400 && !tail_is(&s, "CM") { s.push_str("CD"); } else { rep(&mut s, 'C', (num % 500) / 100); }
        if num % 100 >= 90 { s.push_str("XC"); } else { rep(&mut s, 'L', (num % 100) / 50); }
        if num % 50 >= 40 && !tail_is(&s, "XC") { s.push_str("XL"); } else { rep(&mut s, 'X', (num % 50) / 10); }
        if num % 10 >= 9 { s.push_str("IX"); } else { rep(&mut s, 'V', (num % 10) / 5); }
        if num % 5 >= 4 && !tail_is(&s, "IX") { s.push_str("IV"); } else { rep(&mut s, 'I', num % 5); }
        s
    }
}
