// 714. Best Time to Buy and Sell Stock with Transaction Fee
package sol

import "math"

func maxProfit(prices []int, fee int) int {
	// pre0 持有现金，pre1 持有股票；用 -Inf 代表 Python 的 -inf
	pre0, pre1 := 0.0, math.Inf(-1)
	for _, x := range prices {
		p := float64(x)
		p0, p1 := pre1+p-float64(fee), pre0-p
		if p0 > pre0 {
			pre0 = p0
		}
		if p1 > pre1 {
			pre1 = p1
		}
	}
	return int(pre0)
}
