// 304. Range Sum Query 2D - Immutable
package sol

// NumMatrix 二维前缀和，sums 比原矩阵多一行一列，SumRegion O(1) 容斥求和。
type NumMatrix304 struct {
	sums [][]int
}

// Constructor304 构造二维前缀和数组。
func Constructor304(matrix [][]int) *NumMatrix304 {
	rows := len(matrix)
	cols := 0
	if rows > 0 {
		cols = len(matrix[0])
	}
	sums := make([][]int, rows+1)
	for i := range sums {
		sums[i] = make([]int, cols+1)
	}
	for i := 0; i < rows; i++ {
		for j := 0; j < cols; j++ {
			sums[i+1][j+1] = sums[i][j+1] + sums[i+1][j] - sums[i][j] + matrix[i][j]
		}
	}
	return &NumMatrix304{sums: sums}
}

// SumRegion 用前缀和容斥求矩形 [row1,col1]-[row2,col2] 的和。
func (m *NumMatrix304) SumRegion(row1 int, col1 int, row2 int, col2 int) int {
	s := m.sums
	return s[row2+1][col2+1] - s[row2+1][col1] - s[row1][col2+1] + s[row1][col1]
}
