// 59. Spiral Matrix II
package sol

func generateMatrix(n int) [][]int {
	// 按螺旋方向填充，遇到边界或已填格子就右转
	matrix := make([][]int, n)
	for i := range matrix {
		matrix[i] = make([]int, n)
	}
	num, i, j := 1, 0, 0
	dir := byte('r')
	for i >= 0 && i < n && j >= 0 && j < n && matrix[i][j] == 0 {
		matrix[i][j] = num
		num++
		switch dir {
		case 'r':
			if j+1 < n && matrix[i][j+1] == 0 {
				j++
			} else {
				i++
				dir = 'd'
			}
		case 'd':
			if i+1 < n && matrix[i+1][j] == 0 {
				i++
			} else {
				j--
				dir = 'l'
			}
		case 'l':
			if j > 0 && matrix[i][j-1] == 0 {
				j--
			} else {
				i--
				dir = 'u'
			}
		default:
			if i > 0 && matrix[i-1][j] == 0 {
				i--
			} else {
				j++
				dir = 'r'
			}
		}
	}
	return matrix
}
