// 906. Super Palindromes
impl Solution {
    // 判断 v 的十进制表示是否为回文
    fn is_pal(v: i64) -> bool {
        let s = v.to_string();
        let b: Vec<char> = s.chars().collect();
        let n = b.len();
        for i in 0..n / 2 {
            if b[i] != b[n - 1 - i] {
                return false;
            }
        }
        true
    }

    // 由根 i 构造回文：odd=false 得 x + reverse(x)；odd=true 得 x + reverse(x 去掉末位)
    fn build_pal(i: i64, odd: bool) -> i64 {
        let x = i.to_string();
        let b: Vec<char> = x.chars().collect();
        let mut out: Vec<char> = b.clone();
        let start = if odd { b.len() as i32 - 2 } else { b.len() as i32 - 1 };
        let mut t = start;
        loop {
            out.push(b[t as usize]);
            if t == 0 {
                break;
            }
            t -= 1;
        }
        out.iter().collect::<String>().parse::<i64>().unwrap()
    }

    pub fn superpalindromes_in_range(left: String, right: String) -> i32 {
        let l: i64 = left.parse().unwrap();
        let r: i64 = right.parse().unwrap();

        // 计算左右边界的平方根并取整
        let left_sqrt = (l as f64).sqrt().floor() as i64;
        let right_sqrt = (r as f64).sqrt().ceil() as i64;

        // 根据平方根的位数与奇偶性，确定回文根的位数范围
        let mut n1 = left_sqrt.to_string().len();
        let mut n2 = right_sqrt.to_string().len();
        n1 = if n1 % 2 == 0 { n1 / 2 } else { n1 / 2 + 1 };
        n2 = if n2 % 2 == 0 { n2 / 2 } else { n2 / 2 + 1 };

        // 回文根的起始与结束值：start = 10^(n1-1)，end = 10^n2
        let mut start: i64 = 1;
        for _ in 0..n1 - 1 {
            start *= 10;
        }
        let mut end: i64 = 1;
        for _ in 0..n2 {
            end *= 10;
        }

        let mut ans = 0;
        let mut i = start;
        while i < end {
            let x = i.to_string();
            let num1 = Self::build_pal(i, false);
            let num2 = if x.len() % 2 == 1 { Self::build_pal(i, true) } else { 0 };
            for &num in &[num1, num2] {
                if num == 0 {
                    continue;
                }
                // num > 1e9 时 num*num > 1e18 >= R，必不落在 [L,R]，跳过避免溢出
                if num > 1_000_000_000 {
                    continue;
                }
                let cand = num * num;
                if l <= cand && cand <= r && Self::is_pal(cand) {
                    ans += 1;
                }
            }
            i += 1;
        }
        ans
    }
}
