// 322. 零钱兑换
package sol

const inf322 = 0x3f3f3f3f

// coinChange 返回凑成 amount 所需的最少硬币数，凑不出返回 -1
func coinChange(coins []int, amount int) int {
	// dp[i] 表示凑成金额 i 所需的最少硬币数
	dp := make([]int, amount+1)
	dp[0] = 0
	for i := 1; i <= amount; i++ {
		dp[i] = inf322
	}
	// 依次计算每个金额的最小硬币数
	for i := 1; i <= amount; i++ {
		for _, c := range coins {
			if i-c >= 0 && dp[i-c]+1 < dp[i] {
				dp[i] = dp[i-c] + 1
			}
		}
	}
	// 仍为无穷表示无法构成目标金额，返回 -1
	if dp[amount] != inf322 {
		return dp[amount]
	}
	return -1
}
