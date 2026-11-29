// 413. Arithmetic Slices
package sol

// 统计等差子数组个数。Python 版在末尾追加 inf 作为哨兵以闭合最后一段，
// 这里用 i == n 的分支模拟该哨兵。
func numberOfArithmeticSlices(A []int) int {
	n := len(A)
	if n < 3 {
		return 0
	}
	d := int64(A[1]) - int64(A[0])
	l := 0
	var res int64
	for i := 2; i <= n; i++ {
		if i == n || d != int64(A[i])-int64(A[i-1]) {
			diff := int64(i - l - 2)
			if diff > 0 {
				res += diff * (diff + 1) / 2
			}
			if i < n {
				d = int64(A[i]) - int64(A[i-1])
				l = i - 1
			}
		}
	}
	return int(res)
}
