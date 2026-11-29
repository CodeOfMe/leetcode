// 1042. Flower Planting With No Adjacent
package sol

// gardenNoAdj 邻接表 + 贪心，每个花园取 1..4 中最小未被相邻占用的颜色
func gardenNoAdj(N int, paths [][]int) []int {
	res := make([]int, N)
	G := make([][]int, N)
	for _, p := range paths {
		G[p[0]-1] = append(G[p[0]-1], p[1]-1)
		G[p[1]-1] = append(G[p[1]-1], p[0]-1)
	}
	for i := 0; i < N; i++ {
		used := map[int]bool{}
		for _, j := range G[i] {
			used[res[j]] = true
		}
		for c := 1; c <= 4; c++ {
			if !used[c] {
				res[i] = c
				break
			}
		}
	}
	return res
}
