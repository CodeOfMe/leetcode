// 714. Best Time to Buy and Sell Stock with Transaction Fee
import java.util.*;
class Solution {
    public int maxProfit(int[] prices, int fee) {
        // pre0 持有现金，pre1 持有股票；用 -Infinity 代表 Python 的 -inf
        double pre0 = 0, pre1 = Double.NEGATIVE_INFINITY;
        for (int x : prices) {
            double p = x;
            double p0 = pre1 + p - fee, p1 = pre0 - p;
            if (p0 > pre0) pre0 = p0;
            if (p1 > pre1) pre1 = p1;
        }
        return (int) pre0;
    }
}
