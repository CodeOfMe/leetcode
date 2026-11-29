// 808. Soup Servings
package sol

import "math"

func soupServings(n int) float64 {
	// 当 N 很大时结果趋近 1，直接返回。
	if n > 4800 {
		return 1
	}
	visited := map[[2]int]float64{}
	var dfs func(a, b int) float64
	dfs = func(a, b int) float64 {
		if v, ok := visited[[2]int{a, b}]; ok {
			return v
		}
		if a <= 0 || b <= 0 {
			if a < b {
				return 1
			} else if a == b {
				return 0.5
			}
			return 0
		}
		res := 0.25 * (dfs(a-100, b) + dfs(a-75, b-25) + dfs(a-50, b-50) + dfs(a-25, b-75))
		visited[[2]int{a, b}] = res
		return res
	}
	v := dfs(n, n)
	// round 到 5 位小数，对应 Python 的 round(...,5)
	return math.Round(v*100000) / 100000
}
