// 1040. Moving Stones Until Consecutive II
package sol

import "sort"

func numMovesStonesII(A []int) []int {
	sort.Ints(A)
	n := len(A)
	// high 取两端留空与去端内部空位的较大者
	high := A[n-1] - A[0] + 1 - n
	if alt := A[n-2] - A[1] + 1; alt > high {
		high = alt
	}
	low := n
	i := 0
	// 滑动窗口求最少移动次数
	for j := 0; j < n; j++ {
		for A[j]-A[i] >= n {
			i++
		}
		if j-i+1 == n-1 && A[j]-A[i] == n-2 {
			if 2 < low {
				low = 2
			}
		} else if v := n - (j - i + 1); v < low {
			low = v
		}
	}
	return []int{low, high}
}
