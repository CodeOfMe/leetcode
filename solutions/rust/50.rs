// 50. Pow(x, n)
impl Solution {
    pub fn my_pow(x: f64, n: i32) -> f64 {
        // 快速幂：递归计算 x 的 n 次方。用 i64 避免 n = i32::MIN 取反溢出。
        Self::pow_rec(x, n as i64)
    }

    fn pow_rec(x: f64, n: i64) -> f64 {
        let (mut x, mut n) = (x, n);
        if n < 0 {
            // 指数为负，取反并把基数换成 1/x
            n = -n;
            x = 1.0 / x;
        }
        if n == 0 {
            return 1.0; // 任何数的 0 次方都是 1
        }
        let half = Self::pow_rec(x, n / 2);
        // n 为偶数返回 half*half，否则再乘一个 x
        if n % 2 == 1 {
            x * half * half
        } else {
            half * half
        }
    }
}
