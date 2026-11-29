// 891. Sum of Subsequence Widths
package sol

import "sort"

func sumSubseqWidths(A []int) int {
	sort.Ints(A) // 排序
	const MOD int64 = 1000000007
	var res int64 = 0
	n := len(A)
	for i := 0; i < n; i++ {
		res *= 2
		res -= int64(A[i])
		res += int64(A[n-1-i]) // res += A[~i]
		res %= MOD
	}
	res %= MOD
	if res < 0 {
		res += MOD // 与 Python 取模对齐，结果非负
	}
	return int(res)
}
