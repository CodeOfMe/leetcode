// 135. Candy
import java.util.*;
class Solution {
    public int candy(int[] ratings) {
        int n = ratings.length;
        // 初始化动态规划数组，每个孩子至少得到一颗糖
        int[] dp = new int[n];
        Arrays.fill(dp, 1);

        // 从前向后遍历
        for (int i = 1; i < n; i++) {
            // 当前评分比前一个高，糖果数为前一个 + 1
            if (ratings[i] > ratings[i - 1])
                dp[i] = dp[i - 1] + 1;
        }

        // 从后向前遍历
        for (int i = n - 2; i >= 0; i--) {
            // 当前比下一个高且糖果数不超过下一个，则重新分配
            if (ratings[i] > ratings[i + 1] && dp[i] <= dp[i + 1])
                dp[i] = dp[i + 1] + 1;
        }

        // 返回糖果总数
        long s = 0;
        for (int v : dp) s += v;
        return (int) s;
    }
}
