// 322. 零钱兑换
impl Solution {
    // dp[i] 表示凑成金额 i 所需的最少硬币数，凑不出记为正无穷
    pub fn coin_change(coins: Vec<i32>, amount: i32) -> i32 {
        let amount = amount as usize;
        let inf = i32::MAX / 2; // 用一个足够大的数代替正无穷
        let mut dp = vec![inf; amount + 1];
        dp[0] = 0;
        // 依次计算每个金额的最小硬币数
        for i in 1..=amount {
            for &c in &coins {
                let c = c as usize;
                if i >= c {
                    dp[i] = dp[i].min(dp[i - c] + 1);
                }
            }
        }
        // 仍为无穷表示无法构成目标金额，返回 -1
        if dp[amount] != inf {
            dp[amount] as i32
        } else {
            -1
        }
    }
}
