// 688. Knight Probability in Chessboard
package sol

func dfs688(i, j int, p float64, k, N, K int, memo [][][]float64) float64 {
	if i >= 0 && i < N && j >= 0 && j < N && k < K {
		sm := 0.0
		dx := [8]int{-1, -2, -2, -1, 1, 2, 2, 1}
		dy := [8]int{-2, -1, 1, 2, 2, 1, -1, -2}
		for d := 0; d < 8; d++ {
			ni, nj := i+dx[d], j+dy[d]
			inb := ni >= 0 && ni < N && nj >= 0 && nj < N
			if inb && memo[ni][nj][k] >= 0 {
				sm += memo[ni][nj][k]
			} else {
				val := dfs688(ni, nj, p/8, k+1, N, K, memo)
				if inb {
					memo[ni][nj][k] = val
				}
				sm += val
			}
		}
		return sm
	}
	if i >= 0 && i < N && j >= 0 && j < N {
		return p
	}
	return 0
}

// knightProbability 记忆化递归，概率 p 由层数唯一决定
func knightProbability(N int, K int, r int, c int) float64 {
	memo := make([][][]float64, N)
	for i := 0; i < N; i++ {
		memo[i] = make([][]float64, N)
		for j := 0; j < N; j++ {
			memo[i][j] = make([]float64, K+1)
			for k := 0; k <= K; k++ {
				memo[i][j][k] = -1
			}
		}
	}
	return dfs688(r, c, 1.0, 0, N, K, memo)
}
