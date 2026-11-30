// 633. Sum of Square Numbers
impl Solution {
    // 遍历 0..sqrt(c)，检查 c - i*i 是否为完全平方数
    pub fn judge_square_sum(c: i32) -> bool {
        let cc = c as i64;
        let mut i: i64 = 0;
        while i * i <= cc {
            let rem = cc - i * i;
            let mut s = (rem as f64).sqrt() as i64;
            while (s + 1) * (s + 1) <= rem {
                s += 1;
            }
            while s * s > rem {
                s -= 1;
            }
            if s * s == rem {
                return true;
            }
            i += 1;
        }
        false
    }
}
