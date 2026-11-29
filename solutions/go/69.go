// 69. Sqrt(x)
package sol

func mySqrt(x int) int {
	// 二分查找平方根向下取整
	l, r := 0, x
	for l <= r {
		mid := (l + r) / 2
		if mid*mid <= x {
			l = mid + 1
		} else {
			r = mid - 1
		}
	}
	return l - 1
}
