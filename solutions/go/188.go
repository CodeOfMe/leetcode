// 188. Best Time to Buy and Sell Stock IV
package sol

// 若 k 不小于天数一半，正收益直接累加；否则用 DP
func maxProfit(k int, prices []int) int {
    if k >= len(prices)/2 {
        s := 0
        for i := 1; i < len(prices); i++ {
            if d := prices[i] - prices[i-1]; d > 0 {
                s += d
            }
        }
        return s
    }
    const NEG = -1 << 40
    dp0 := make([]int, k+1)
    dp1 := make([]int, k+1)
    for i := range dp1 {
        dp1[i] = NEG
    }
    for _, price := range prices {
        for i := 0; i <= k; i++ {
            if i > 0 && dp1[i-1]+price > dp0[i] {
                dp0[i] = dp1[i-1] + price
            }
            if dp0[i]-price > dp1[i] {
                dp1[i] = dp0[i] - price
            }
        }
    }
    return dp0[k]
}
