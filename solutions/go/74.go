// 74. Search a 2D Matrix
package sol

func searchMatrix(matrix [][]int, target int) bool {
	// 把矩阵拉直成一维有序数组做二分
	if len(matrix) == 0 {
		return false
	}
	m, n := len(matrix), len(matrix[0])
	lo, hi := 0, m*n-1
	for lo <= hi {
		mid := lo + (hi-lo)/2
		v := matrix[mid/n][mid%n]
		if v == target {
			return true
		} else if v < target {
			lo = mid + 1
		} else {
			hi = mid - 1
		}
	}
	return false
}
