// 1012. Numbers With Repeated Digits
impl Solution {
    // 判断 n 十进制是否含重复数字
    fn has_repeated(n: i32) -> bool {
        if n == 0 {
            return false;
        }
        let mut cnt = [0i32; 10];
        let mut n = n;
        while n > 0 {
            let d = (n % 10) as usize;
            cnt[d] += 1;
            if cnt[d] > 1 {
                return true;
            }
            n /= 10;
        }
        false
    }

    // 排列数 P(n,k)
    fn permutation(n: i32, k: i32) -> i32 {
        let mut prod = 1;
        for i in 0..k {
            prod *= n - i;
        }
        prod
    }

    // 恰好 n 位无重复数字（不以 0 开头）的个数，n>=1
    fn n_digit_no_repeat(n: i32) -> i32 {
        if n == 1 {
            9
        } else {
            9 * Self::permutation(9, n - 1)
        }
    }

    pub fn num_dup_digits_at_most_n(n: i32) -> i32 {
        let n_str = n.to_string();
        let n_digit = n_str.len() as i32;
        let digits: Vec<i32> = n_str.chars().map(|c| (c as i32) - ('0' as i32)).collect();
        let mut result = n - 1; // 初始：小于 n 的非重复数个数
        for i in 1..n_digit {
            result -= Self::n_digit_no_repeat(i);
        }
        let mut prefix = 0;
        for i in 0..n_digit {
            let start = if i == 0 && digits[i as usize] > 0 { 1 } else { 0 };
            let mut j = start;
            while j < digits[i as usize] {
                if Self::has_repeated(prefix * 10 + j) {
                    j += 1;
                    continue;
                }
                result -= Self::permutation(9 - i, n_digit - 1 - i);
                j += 1;
            }
            prefix = prefix * 10 + digits[i as usize];
        }
        result + if Self::has_repeated(n) { 1 } else { 0 }
    }
}
