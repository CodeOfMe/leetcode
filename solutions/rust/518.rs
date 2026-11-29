// 518. Coin Change II
impl Solution {
    // 凑零钱方案数（组合，不计顺序）。dp[i] 表示凑出金额 i 的方案数。
    // 外层枚举硬币，内层从小到大更新，保证每种硬币可重复使用且不重复计数组合。
    pub fn change(amount: i32, coins: Vec<i32>) -> i32 {
        let mut dp = vec![0i32; (amount + 1) as usize];
        dp[0] = 1; // 凑出 0 的方案数为 1（什么都不选）
        for &coin in &coins {
            let coin = coin as usize;
            for i in coin..=(amount as usize) {
                dp[i] += dp[i - coin];
            }
        }
        dp[amount as usize]
    }
}
