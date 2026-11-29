// 592. Fraction Addition
impl Solution {
    fn gcd(a: i64, b: i64) -> i64 {
        let (mut a, mut b) = (a.abs(), b.abs());
        while b != 0 {
            let t = a % b;
            a = b;
            b = t;
        }
        a
    }

    fn lcm(x: i64, y: i64) -> i64 {
        if x == 0 || y == 0 {
            return 0;
        }
        let mut v = x / Self::gcd(x, y);
        if v < 0 {
            v = -v;
        }
        v * y
    }

    // 解析字符串中的一个分数片段
    fn calc(e: &[u8], i: usize) -> (i64, i64) {
        let n = e.len();
        let mut l = i - 1;
        let mut r = i + 1;
        while l > 0 && e[l - 1].is_ascii_digit() {
            l -= 1;
        }
        while r < n - 1 && e[r + 1].is_ascii_digit() {
            r += 1;
        }
        let mut num: i64 = e[l..i]
            .iter()
            .fold(0, |acc, &c| acc * 10 + (c - b'0') as i64);
        if l > 0 && e[l - 1] == b'-' {
            num = -num;
        }
        let den: i64 = e[i + 1..r + 1]
            .iter()
            .fold(0, |acc, &c| acc * 10 + (c - b'0') as i64);
        (num, den)
    }

    pub fn fraction_addition(expression: String) -> String {
        let e = expression.as_bytes();
        let mut num: i64 = 0;
        let mut den: i64 = 1;
        let mut started = false;
        for i in 0..e.len() {
            if e[i] == b'/' {
                let (l2, d2) = Self::calc(e, i);
                if !started {
                    num = l2;
                    den = d2;
                    started = true;
                } else {
                    let new_d = Self::lcm(den, d2);
                    let new_n = num * (new_d / den) + l2 * (new_d / d2);
                    if new_n != 0 {
                        let g = Self::gcd(new_d, new_n);
                        num = new_n / g;
                        den = new_d / g;
                    } else {
                        num = 0;
                        den = 1;
                    }
                }
            }
        }
        format!("{}/{}", num, den)
    }
}
