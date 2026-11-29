// 931. Minimum Falling Path Sum
package sol

// 自第二行起，每个元素累加上一行相邻三格的最小值，最后取末行最小
func minFallingPathSum(A [][]int) int {
	n := len(A)
	for i := 1; i < n; i++ {
		for j := 0; j < n; j++ {
			lo := j - 1
			if lo < 0 {
				lo = 0
			} // max(0, j-1)
			hi := j + 1
			if hi > n-1 {
				hi = n - 1
			}
			mn := A[i-1][j]
			for k := lo; k <= hi; k++ {
				if A[i-1][k] < mn {
					mn = A[i-1][k]
				}
			}
			A[i][j] += mn
		}
	}
	res := A[n-1][0]
	for j := 1; j < n; j++ {
		if A[n-1][j] < res {
			res = A[n-1][j]
		}
	}
	return res
}
