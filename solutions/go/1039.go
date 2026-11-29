// 1039. Minimum Score Triangulation of Polygon
package sol

func minScoreTriangulation(A []int) int {
	n := len(A)
	// 区间 DP，memo[i][j] 记录 dp(i,j)，-1 表示未计算
	memo := make([][]int, n)
	for i := range memo {
		memo[i] = make([]int, n)
		for j := range memo[i] {
			memo[i][j] = -1
		}
	}
	var dp func(i, j int) int
	dp = func(i, j int) int {
		if memo[i][j] != -1 {
			return memo[i][j]
		}
		best := 1<<62
		for k := i + 1; k < j; k++ {
			v := dp(i, k) + dp(k, j) + A[i]*A[j]*A[k]
			if v < best {
				best = v
			}
		}
		if best == 1<<62 {
			best = 0
		}
		memo[i][j] = best
		return best
	}
	return dp(0, n-1)
}
