// 984. String Without AAA or BBB
impl Solution {
    pub fn str_without3a3b(mut a: i32, mut b: i32) -> String {
        let mut s = String::new();
        while a > 0 || b > 0 {
            if a >= b {
                let ca = if a >= 2 { 2 } else { 1 };
                let cb = if a - ca - b < 1 && b >= 2 {
                    2
                } else if b > 0 {
                    1
                } else {
                    0
                };
                for _ in 0..ca {
                    s.push('a');
                }
                for _ in 0..cb {
                    s.push('b');
                }
                a -= ca;
                b -= cb;
            } else {
                let cb = if b >= 2 { 2 } else { 1 };
                let ca = if b - cb - a < 1 && a >= 2 {
                    2
                } else if a > 0 {
                    1
                } else {
                    0
                };
                for _ in 0..cb {
                    s.push('b');
                }
                for _ in 0..ca {
                    s.push('a');
                }
                a -= ca;
                b -= cb;
            }
        }
        s
    }
}
