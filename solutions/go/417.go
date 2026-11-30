// 417. Pacific Atlantic Water Flow
package sol

// 从太平洋/大西洋边界出发做 DFS：水能从某格流向海洋，当且仅当存在一条非递减路径通向边界。
// pac/atl 分别记录能流入太平洋/大西洋的格子，交集即为答案。
func pacificAtlantic(heights [][]int) [][]int {
	m := len(heights)
	if m == 0 || len(heights[0]) == 0 {
		return [][]int{}
	}
	n := len(heights[0])

	pac := make([][]bool, m)
	atl := make([][]bool, m)
	for i := range pac {
		pac[i] = make([]bool, n)
		atl[i] = make([]bool, n)
	}

	var explore func(i, j int, ocean [][]bool)
	explore = func(i, j int, ocean [][]bool) {
		ocean[i][j] = true
		if i > 0 && !ocean[i-1][j] && heights[i-1][j] >= heights[i][j] {
			explore(i-1, j, ocean)
		}
		if i+1 < m && !ocean[i+1][j] && heights[i+1][j] >= heights[i][j] {
			explore(i+1, j, ocean)
		}
		if j > 0 && !ocean[i][j-1] && heights[i][j-1] >= heights[i][j] {
			explore(i, j-1, ocean)
		}
		if j+1 < n && !ocean[i][j+1] && heights[i][j+1] >= heights[i][j] {
			explore(i, j+1, ocean)
		}
	}

	// 从边界出发标记可达海洋的格子
	for i := 0; i < m; i++ {
		if !pac[i][0] {
			explore(i, 0, pac)
		}
		if !atl[m-1][i] {
			explore(m-1, i, atl)
		}
	}
	for j := 0; j < n; j++ {
		if !pac[0][j] {
			explore(0, j, pac)
		}
		if !atl[j][n-1] {
			explore(j, n-1, atl)
		}
	}

	res := [][]int{}
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if pac[i][j] && atl[i][j] {
				res = append(res, []int{i, j})
			}
		}
	}
	return res
}
