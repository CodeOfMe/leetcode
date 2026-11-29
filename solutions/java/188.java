// 188. Best Time to Buy and Sell Stock IV
import java.util.*;
class Solution {
    // 若 k 不小于天数一半，正收益直接累加；否则 DP
    public int maxProfit(int k, int[] prices) {
        if (k >= prices.length / 2) {
            int s = 0;
            for (int i = 1; i < prices.length; i++)
                if (prices[i] - prices[i - 1] > 0) s += prices[i] - prices[i - 1];
            return s;
        }
        final int NEG = Integer.MIN_VALUE / 2;
        int[] dp0 = new int[k + 1], dp1 = new int[k + 1];
        Arrays.fill(dp1, NEG);
        for (int price : prices) {
            for (int i = 0; i <= k; i++) {
                if (i > 0 && dp1[i - 1] + price > dp0[i]) dp0[i] = dp1[i - 1] + price;
                if (dp0[i] - price > dp1[i]) dp1[i] = dp0[i] - price;
            }
        }
        return dp0[k];
    }
}
