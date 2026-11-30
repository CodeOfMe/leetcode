// 879. Profitable Schemes
package sol

// 动态规划：dp[i][j] 表示利润恰好达到（封顶到 P）为 i、人数为 j 的方案数。
// 起始状态 dp[0][0] = 1（不选任何团队）。逐团队逆序更新，避免重复使用同一团队。
// 由于方案数可能很大，这里在每次累加时取模，与 Python 末尾取模结果等价。
func profitableSchemes(G int, P int, group []int, profit []int) int {
	const MOD = 1000000007
	dp := make([][]int, P+1)
	for i := range dp {
		dp[i] = make([]int, G+1)
	}
	dp[0][0] = 1 // 起始状态：无团队时利润为 0 且人数为 0 的情况只有一种方案

	for t := range profit {
		p, g := profit[t], group[t]
		// 利润从 P 到 0 逆序遍历，确保已计算过的状态可用
		for i := P; i >= 0; i-- {
			// 人数从 G-g 到 0 逆序遍历，保证数据正确更新
			for j := G - g; j >= 0; j-- {
				ni := i + p
				if ni > P {
					ni = P
				}
				dp[ni][j+g] = (dp[ni][j+g] + dp[i][j]) % MOD
			}
		}
	}

	// 返回满足条件的所有方案总数取模
	ans := 0
	for j := 0; j <= G; j++ {
		ans = (ans + dp[P][j]) % MOD
	}
	return ans
}
