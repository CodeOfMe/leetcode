// 1043. Partition Array for Maximum Sum
impl Solution {
    pub fn max_sum_after_partitioning(a: Vec<i32>, k: i32) -> i32 {
        let n = a.len();
        let k = k as usize;
        let mut dp = vec![0; n + k];
        for i in 0..n {
            let mut cur_max = 0;
            let mut kk = 1;
            while kk <= k && kk <= i + 1 {
                cur_max = cur_max.max(a[i - kk + 1]);
                let prev = if i >= kk { dp[i - kk] } else { 0 }; // Python dp[-1]=0
                dp[i] = dp[i].max(prev + cur_max * kk as i32);
                kk += 1;
            }
        }
        dp[n - 1]
    }
}
