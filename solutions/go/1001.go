// 1001. Grid Illumination
package sol

func gridIllumination(N int, lamps [][]int, queries [][]int) []int {
	// 初始化灯的状态集合和方向计数器
	lampsOn := map[[2]int]bool{}
	rowsOn := map[int]int{}
	colsOn := map[int]int{}
	diagTLBR := map[int]int{} // 主对角线：c - r
	diagBLTR := map[int]int{} // 副对角线：c + r - N

	// 将所有开启的灯的位置加入集合，并更新方向计数器
	for _, p := range lamps {
		r, c := p[0], p[1]
		if lampsOn[[2]int{r, c}] {
			continue // 去重，避免重复计数
		}
		lampsOn[[2]int{r, c}] = true
		rowsOn[r]++
		colsOn[c]++
		diagTLBR[c-r]++
		diagBLTR[c+r-N]++
	}

	result := []int{}
	// 对每个查询位置进行检查
	for _, q := range queries {
		r, c := q[0], q[1]
		if rowsOn[r] > 0 || colsOn[c] > 0 || diagTLBR[c-r] > 0 || diagBLTR[c+r-N] > 0 {
			result = append(result, 1) // 灯照亮
		} else {
			result = append(result, 0) // 灯未照亮
		}

		// 检查周围（含自身）九宫格内的灯并熄灭、更新状态
		dr := [9]int{0, 0, 0, -1, -1, -1, 1, 1, 1}
		dc := [9]int{0, -1, 1, 0, -1, 1, 0, -1, 1}
		for k := 0; k < 9; k++ {
			nr, nc := r+dr[k], c+dc[k]
			if lampsOn[[2]int{nr, nc}] {
				delete(lampsOn, [2]int{nr, nc})
				rowsOn[nr]--
				colsOn[nc]--
				diagTLBR[nc-nr]--
				diagBLTR[nc+nr-N]--
			}
		}
	}
	return result
}
