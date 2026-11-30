// 1155. Number of Dice Rolls With Target Sum
impl Solution {
    // dp[i][j] 表示用 i 个骰子凑出和 j 的方案数
    pub fn num_rolls_to_target(d: i32, f: i32, target: i32) -> i32 {
        let d = d as usize;
        let f = f as usize;
        let target = target as usize;
        let modulus: i64 = 1_000_000_007;
        let mut dp = vec![vec![0i64; target + 1]; d + 1];
        dp[0][0] = 1; // 0 个骰子得到和 0 的唯一方案
        for num_dice in 1..=d {
            for face in 1..=f {
                let mut sum_val = 0;
                while sum_val + face <= target {
                    dp[num_dice][sum_val + face] += dp[num_dice - 1][sum_val];
                    dp[num_dice][sum_val + face] %= modulus;
                    sum_val += 1;
                }
            }
        }
        dp[d][target] as i32
    }
}
