// 764. Largest Plus Sign
package sol

// dp[i][j][0..3] 分别是该点向上/左/下/右连续 1 的最大长度。矿点跳过。
func orderOfLargestPlusSign(N int, mines [][]int) int {
	mineSet := map[int]bool{}
	for _, m := range mines {
		mineSet[m[0]*N+m[1]] = true
	}

	dp := make([][][]int, N)
	for i := 0; i < N; i++ {
		dp[i] = make([][]int, N)
		for j := 0; j < N; j++ {
			dp[i][j] = []int{0, 0, 0, 0}
		}
	}

	res := 0
	// 上、左方向
	for i := 0; i < N; i++ {
		for j := 0; j < N; j++ {
			if !mineSet[i*N+j] {
				if i > 0 {
					dp[i][j][0] = dp[i-1][j][0] + 1
				} else {
					dp[i][j][0] = 1
				}
				if j > 0 {
					dp[i][j][1] = dp[i][j-1][1] + 1
				} else {
					dp[i][j][1] = 1
				}
			}
		}
	}
	// 下、右方向，并更新结果
	for i := N - 1; i >= 0; i-- {
		for j := N - 1; j >= 0; j-- {
			if !mineSet[i*N+j] {
				if i+1 < N {
					dp[i][j][2] = dp[i+1][j][2] + 1
				} else {
					dp[i][j][2] = 1
				}
				if j+1 < N {
					dp[i][j][3] = dp[i][j+1][3] + 1
				} else {
					dp[i][j][3] = 1
				}
				m := dp[i][j][0]
				for d := 1; d < 4; d++ {
					if dp[i][j][d] < m {
						m = dp[i][j][d]
					}
				}
				if m > res {
					res = m
				}
			}
		}
	}
	return res
}
