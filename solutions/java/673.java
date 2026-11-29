// 673. Number of Longest Increasing Subsequence
import java.util.*;
class Solution {
    // dp[j] = {以 j 结尾的 LIS 长度, 该长度的数量}
    public int findNumberOfLIS(int[] nums) {
        int n = nums.length;
        if (n == 0) return 0;
        int[][] dp = new int[n][2];
        for (int i = 0; i < n; i++) { dp[i][0] = 1; dp[i][1] = 1; }
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (nums[j] > nums[i]) {
                    if (dp[i][0] >= dp[j][0]) { dp[j][0] = dp[i][0] + 1; dp[j][1] = dp[i][1]; }
                    else if (dp[i][0] == dp[j][0] - 1) dp[j][1] += dp[i][1];
                }
        // 排序后统计最长长度的数量之和
        Arrays.sort(dp, (a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);
        int maxLen = dp[n - 1][0];
        long total = 0;
        for (int[] d : dp) if (d[0] == maxLen) total += d[1];
        return (int) total;
    }
}
