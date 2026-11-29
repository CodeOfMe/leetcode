// 1191. K-Concatenation Maximum Sum
impl Solution {
    // Kadane 算法：最大子数组和（允许空子数组，故下界为 0）
    fn kadane(arr: &[i32]) -> i64 {
        let mut res: i64 = 0;
        let mut cur: i64 = 0;
        for &num in arr {
            let n = num as i64;
            cur = n.max(n + cur);
            res = res.max(cur);
        }
        res
    }

    pub fn k_concatenation_max_sum(arr: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        if k <= 1 {
            return (Self::kadane(&arr) % MOD) as i32;
        }
        // 数组元素总和，取 max(sum, 0)
        let mut sum: i64 = 0;
        for &x in &arr {
            sum += x as i64;
        }
        sum = sum.max(0);
        // 拼接两次的数组
        let mut doubled = arr.clone();
        doubled.extend(arr.iter());
        let res = (((k - 2) as i64 % MOD) * (sum % MOD) + Self::kadane(&doubled)) % MOD;
        res as i32
    }
}
