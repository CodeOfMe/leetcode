// 73. Set Matrix Zeroes
package sol

func setZeroes(matrix [][]int) {
	// 记录含 0 的行与列，再统一置零
	if len(matrix) == 0 {
		return
	}
	m, n := len(matrix), len(matrix[0])
	zr := make([]bool, m)
	zc := make([]bool, n)
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if matrix[i][j] == 0 {
				zr[i] = true
				zc[j] = true
			}
		}
	}
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if zr[i] || zc[j] {
				matrix[i][j] = 0
			}
		}
	}
}
