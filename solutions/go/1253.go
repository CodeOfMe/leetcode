// 1253. Reconstruct a 2-Row Binary Matrix
package sol

// 贪心：列和 2 两行都填 1；列和 1 优先填剩余容量较大的一行；容量不足或最终未归零返回空
func reconstructMatrix(upper int, lower int, colsum []int) [][]int {
	n := len(colsum)
	res := [][]int{make([]int, n), make([]int, n)}
	for j, sm := range colsum {
		if sm == 2 {
			if upper == 0 || lower == 0 {
				return [][]int{}
			}
			upper--
			lower--
			res[0][j] = 1
			res[1][j] = 1
		} else if sm != 0 {
			if upper == 0 && lower == 0 {
				return [][]int{}
			}
			if upper >= lower {
				upper--
				res[0][j] = 1
			} else {
				lower--
				res[1][j] = 1
			}
		}
	}
	if upper != 0 || lower != 0 {
		return [][]int{}
	}
	return res
}
