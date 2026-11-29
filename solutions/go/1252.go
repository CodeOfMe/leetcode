// 1252. Cells with Odd Values in a Matrix
package sol

// 统计每行每列被 increment 次数；格子 (i,j) 改 row[i]+col[j] 次，奇数即计数
func oddCells(n int, m int, indices [][]int) int {
	row := make([]int, n)
	col := make([]int, m)
	for _, v := range indices {
		row[v[0]]++
		col[v[1]]++
	}
	ans := 0
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			ans += (row[i] + col[j]) % 2
		}
	}
	return ans
}
