// 122. Best Time to Buy and Sell Stock II
package sol

// maxProfit 状态机：dp0 持有股票最大利润，dp1 未持有股票最大利润
func maxProfit(prices []int) int {
    dp0 := -1 << 60 // 持有为负无穷
    dp1 := 0        // 未持有为 0
    for _, p := range prices {
        x := max(dp1-p, dp0) // 更新持有状态
        y := max(dp1, dp0+p) // 更新未持有状态
        dp0, dp1 = x, y
    }
    return dp1 // 最后一天不持有的最大利润
}
