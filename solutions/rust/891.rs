// 891. Sum of Subsequence Widths
impl Solution {
    pub fn sum_subseq_widths(mut a: Vec<i32>) -> i32 {
        a.sort_unstable(); // 排序
        const MOD: i64 = 1_000_000_007;
        let mut res: i64 = 0;
        let n = a.len();
        for i in 0..n {
            res *= 2;
            res -= a[i] as i64;
            res += a[n - 1 - i] as i64; // res += A[~i]
            res %= MOD;
        }
        res %= MOD;
        if res < 0 {
            res += MOD; // 与 Python 取模对齐，结果非负
        }
        res as i32
    }
}
