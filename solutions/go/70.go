// 70. Climbing Stairs
package sol

func climbStairs(n int) int {
	// 自顶向下记忆化搜索
	memo := map[int]int{}
	var dfs func(i int) int
	dfs = func(i int) int {
		if i >= n {
			if i == n {
				return 1
			}
			return 0
		}
		if v, ok := memo[i]; ok {
			return v
		}
		memo[i] = dfs(i+1) + dfs(i+2)
		return memo[i]
	}
	return dfs(0)
}
