// 309. Best Time to Buy and Sell Stock III
import java.util.*;
class Solution {
    public int maxProfit(int[] prices) {
        // dp1: max profit while holding a stock; dp2: max profit after the first sell;
        // dp3: max cumulative loss after the second buy (negative). NEG stands for -inf.
        final int NEG = -1000000000;
        int dp1 = 0, dp2 = 0, dp3 = NEG;
        for (int p : prices) {
            int ndp1 = dp3 + p;
            int ndp2 = Math.max(dp1, dp2);
            int ndp3 = Math.max(dp2 - p, dp3);
            dp1 = ndp1; dp2 = ndp2; dp3 = ndp3;
        }
        return Math.max(dp1, dp2);   // return the max profit
    }
}
