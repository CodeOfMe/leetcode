// 866. Prime Palindrome
impl Solution {
    // 判断一个数是否为质数
    fn is_prime(x: i32) -> bool {
        if x < 2 || x % 2 == 0 {
            return x == 2;
        }
        let r = (x as f64).sqrt() as i32;
        let mut i = 3;
        while i <= r {
            if x % i == 0 {
                return false;
            }
            i += 2;
        }
        true
    }

    // 求 >=N 的最小回文质数：由前半段 x 生成回文 y
    pub fn prime_palindrome(n: i32) -> i32 {
        if n >= 8 && n <= 11 {
            return 11; // 特殊情况
        }
        let len = n.to_string().len();
        let mut start = 1;
        for _ in 0..len / 2 {
            start *= 10; // 10^(len//2)
        }
        let mut x = start;
        while x < 100000 {
            let s = x.to_string();
            // 去掉末位后反转拼接到 s 后面
            let t: String = s.chars().rev().skip(1).collect();
            let y: i32 = format!("{}{}", s, t).parse().unwrap(); // 拼成回文
            if y >= n && Self::is_prime(y) {
                return y;
            }
            x += 1;
        }
        -1
    }
}
