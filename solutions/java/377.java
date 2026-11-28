// 377. Combination Sum IV
import java.util.*;
class Solution {
    // 组合总数：dp[s] 表示和为 s 的组合数（考虑顺序），等价于 Python 的记忆化 dfs(0)
    public int combinationSum4(int[] nums, int target) {
        long[] dp = new long[target + 1];
        dp[0] = 1;
        for (int s = 1; s <= target; s++) {
            for (int num : nums)
                if (num <= s) dp[s] += dp[s - num];
        }
        return (int) dp[target];
    }
}
