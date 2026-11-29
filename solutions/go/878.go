// 878. Nth Magical Number
package sol

import "math"

func gcd878(a, b int64) int64 {
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

// count: num 中 A 或 B 的倍数个数（容斥，减去 lcm 的倍数）
func count878(num, A, B, C int64) int64 {
	return num/A + num/B - num/C
}

func nthMagicalNumber(n int, a int, b int) int {
	N, A, B := int64(n), int64(a), int64(b)
	C := A * B / gcd878(A, B)          // 最小公倍数
	l, r := int64(2), int64(math.MaxInt64)
	for l < r {
		mid := l + (r-l)/2              // 避免 l+r 溢出
		if count878(mid, A, B, C) < N {
			l = mid + 1
		} else {
			r = mid
		}
	}
	return int(l % 1000000007)
}
