// 322. 零钱兑换
import java.util.*;

class Solution {
    // dp[i] 表示凑成金额 i 所需的最少硬币数，凑不出记为正无穷
    public int coinChange(int[] coins, int amount) {
        int INF = 0x3f3f3f3f;
        int[] dp = new int[amount + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        // 依次计算每个金额的最小硬币数
        for (int i = 1; i <= amount; i++) {
            for (int c : coins) {
                if (i - c >= 0) dp[i] = Math.min(dp[i], dp[i - c] + 1);
            }
        }
        // 仍为无穷表示无法构成目标金额，返回 -1
        return dp[amount] != INF ? dp[amount] : -1;
    }
}
