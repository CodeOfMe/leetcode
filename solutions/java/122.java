// 122. Best Time to Buy and Sell Stock II
class Solution {
    // 状态机：dp0 持有股票最大利润，dp1 未持有股票最大利润
    public int maxProfit(int[] prices) {
        int dp0 = Integer.MIN_VALUE, dp1 = 0; // 持有为负无穷，未持有为 0
        for (int p : prices) {
            int x = Math.max(dp1 - p, dp0);   // 更新持有状态
            int y = Math.max(dp1, dp0 + p);   // 更新未持有状态
            dp0 = x;
            dp1 = y;
        }
        return dp1;                           // 最后一天不持有的最大利润
    }
}
