// 983. Minimum Cost For Tickets
import java.util.*;
class Solution {
    public int mincostTickets(int[] days, int[] costs) {
        Set<Integer> daySet = new HashSet<>();
        for (int d : days) daySet.add(d);
        int last = days[days.length - 1];
        int[] dp = new int[366];
        for (int i = 1; i <= last; i++) {
            if (!daySet.contains(i)) {
                dp[i] = dp[i - 1];  // 非旅行日继承前一天
            } else {
                dp[i] = Math.min(dp[i - 1] + costs[0],
                        Math.min(dp[Math.max(0, i - 7)] + costs[1],
                                 dp[Math.max(0, i - 30)] + costs[2]));
            }
        }
        return dp[last];
    }
}
