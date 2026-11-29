// 638. Shopping Offers
package sol

// dfs 深度优先搜索：cur 为当前已花费，needs 为剩余需求
func dfs(price []int, special [][]int, cur int, needs []int) int {
	// 不使用任何优惠券的直接购买成本
	val := cur
	for i, n := range needs {
		val += price[i] * n
	}
	// 遍历所有优惠券组合
	for _, s := range special {
		// 检查每种商品数量都不小于优惠券中要求的数量
		ok := true
		for i, n := range needs {
			if n < s[i] {
				ok = false
				break
			}
		}
		if !ok {
			continue
		}
		// 使用优惠券后的新需求
		nxt := make([]int, len(needs))
		for i, n := range needs {
			nxt[i] = n - s[i]
		}
		cand := dfs(price, special, cur+s[len(s)-1], nxt)
		if cand < val {
			val = cand
		}
	}
	return val
}

// shoppingOffers 从 0 元开始按初始需求计算最小花费
func shoppingOffers(price []int, special [][]int, needs []int) int {
	return dfs(price, special, 0, needs)
}
