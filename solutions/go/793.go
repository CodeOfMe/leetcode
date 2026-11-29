// 793. Preimage Size of Factorial Zeroes Function
package sol

import "math"

// 计算 num! 中因子 5 的个数
func count5(num int64) int64 {
	var cnt int64
	for num != 0 {
		cnt += num / 5
		num /= 5
	}
	return cnt
}

// 二分查找最小的 l 使 count(l) >= K，再判断 count(l) 是否恰为 K
func preimageSizeFZF(K int) int {
	var l, r int64 = 0, math.MaxInt64 // 2^63 - 1
	for l < r {
		mid := l + (r-l)/2 // 避免 l+r 溢出
		if count5(mid) < int64(K) {
			l = mid + 1
		} else {
			r = mid
		}
	}
	if count5(l) == int64(K) {
		return int(5 - (l % 5))
	}
	return 0
}
