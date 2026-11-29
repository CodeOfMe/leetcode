// 1175. Prime Arrangements
impl Solution {
    fn fact(x: i32) -> i64 {
        let mut r: i64 = 1;
        const MOD: i64 = 1000000007;
        for i in 2..=x {
            r = r * i as i64 % MOD;
        }
        r
    }
    pub fn num_prime_arrangements(n: i32) -> i32 {
        let primes = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97];
        // 对应 Python 的 bisect(primes, n)：<= n 的质数个数
        let cnt = primes.iter().filter(|&&p| p <= n).count();
        const MOD: i64 = 1000000007;
        (Self::fact(cnt as i32) * Self::fact(n - cnt as i32) % MOD) as i32
    }
}
