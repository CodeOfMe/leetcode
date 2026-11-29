// 766. Toeplitz Matrix
package sol

// 判断矩阵是否为托普利茨矩阵：每个元素都等于其左上方元素。
func isToeplitzMatrix(matrix [][]int) bool {
	m := len(matrix)
	n := len(matrix[0])
	for i := 1; i < m; i++ {
		for j := 1; j < n; j++ {
			if matrix[i][j] != matrix[i-1][j-1] {
				return false
			}
		}
	}
	return true
}
