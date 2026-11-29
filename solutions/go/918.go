// 918. Maximum Sum Circular Subarray
package sol

// 环形子数组最大和：穿过环形边界的子数组 = 前缀和 + 右侧最大后缀和
func maxSubarraySumCircular(A []int) int {
	n := len(A)
	const INF = int(^uint(0) >> 1)
	rMx := make([]int, n+1)
	for i := range rMx {
		rMx[i] = -INF
	}
	lMn, res := INF, -INF
	lSm, rSm, preSm := 0, 0, 0

	// 从右向左前缀和，rMx[i] 为从 i 起的最大后缀和
	for i := n - 1; i >= 0; i-- {
		rSm += A[i]
		if rMx[i+1] > rSm {
			rMx[i] = rMx[i+1]
		} else {
			rMx[i] = rSm
		}
	}
	for i := 0; i < n; i++ {
		preSm += A[i]
		if lSm < lMn {
			lMn = lSm // 最小子数组和，处理环形边界
		}
		t := res
		if preSm > t {
			t = preSm
		}
		if preSm-lMn > t {
			t = preSm - lMn
		}
		if preSm+rMx[i+1] > t {
			t = preSm + rMx[i+1]
		}
		res = t
		lSm += A[i]
	}
	return res
}
