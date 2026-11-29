// 552. Student Attendance Record II
impl Solution {
    // 长度为 n 的出勤记录中，含不超过 1 个 'A' 且不含连续 3 个 'L' 的方案数
    // dp[0..2]: 无 A 且结尾连续 L 数为 0/1/2；dp[3..5]: 已有 1 个 A 且结尾连续 L 数为 0/1/2
    pub fn check_record(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut dp: [i64; 6] = [1, 0, 0, 1, 1, 0];
        for _ in 1..n {
            let s_all = (dp[0] + dp[1] + dp[2] + dp[3] + dp[4] + dp[5]) % MOD;
            let s3 = (dp[3] + dp[4] + dp[5]) % MOD;
            let mut ndp = [0i64; 6];
            ndp[0] = s_all; // sum(dp) % mod
            ndp[1] = dp[0];
            ndp[2] = dp[1];
            ndp[3] = s3; // sum(dp[3:]) % mod
            ndp[4] = dp[3];
            ndp[5] = dp[4];
            dp = ndp;
        }
        let mut total = 0i64;
        for k in 0..6 {
            total = (total + dp[k]) % MOD;
        }
        total as i32
    }
}
