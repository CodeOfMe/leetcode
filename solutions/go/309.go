// 309. Best Time to Buy and Sell Stock III
package sol

func maxProfit(prices []int) int {
    // dp1: max profit while holding a stock; dp2: max profit after the first sell;
    // dp3: max cumulative loss after the second buy (negative). neg stands for -inf.
    const neg = -1000000000
    dp1, dp2, dp3 := 0, 0, neg
    for _, p := range prices {
        ndp1 := dp3 + p
        ndp2 := dp1
        if dp2 > ndp2 {
            ndp2 = dp2
        }
        ndp3 := dp2 - p
        if dp3 > ndp3 {
            ndp3 = dp3
        }
        dp1, dp2, dp3 = ndp1, ndp2, ndp3
    }
    if dp1 > dp2 {
        return dp1
    }
    return dp2
}
