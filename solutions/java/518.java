// 518. Coin Change II
class Solution {
    // 凑零钱方案数（组合，不计顺序）。dp[i] 表示凑出金额 i 的方案数。
    // 外层枚举硬币，内层从小到大更新，保证每种硬币可重复使用且不重复计数组合。
    public int change(int amount, int[] coins) {
        int[] dp = new int[amount + 1];
        dp[0] = 1;   // 凑出 0 的方案数为 1（什么都不选）
        for (int coin : coins)
            for (int i = coin; i <= amount; i++)
                dp[i] += dp[i - coin];
        return dp[amount];
    }
}
