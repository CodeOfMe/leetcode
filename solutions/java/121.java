// 121. Best Time to Buy and Sell Stock
class Solution {
    public int maxProfit(int[] prices) {
        int best = 0, lowest = Integer.MAX_VALUE;
        for (int p : prices) {
            if (p < lowest) lowest = p;
            else best = Math.max(best, p - lowest);
        }
        return best;
    }
}
