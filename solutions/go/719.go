// 719. Find K-th Smallest Pair Distance
package sol

import "sort"

// 计算差值不超过 value 的对数：对每个 i，用二分找第一个 > array[i]+value 的位置（从 i 起），
// 减去 i+1 得到满足条件的对数。忠实还原 Python 的 bisect_right 思路。
func countPairsLTE(a []int, value int) int {
	total := 0
	for i := 0; i < len(a); i++ {
		// 在 [i, n) 中第一个 > a[i]+value 的下标
		target := a[i] + value
		lo, hi := i, len(a)
		for lo < hi {
			mid := lo + (hi-lo)/2
			if a[mid] <= target {
				lo = mid + 1
			} else {
				hi = mid
			}
		}
		total += lo - i - 1
	}
	return total
}

func smallestDistancePair(nums []int, k int) int {
	sort.Ints(nums)
	n := len(nums)
	// low 取相邻元素最小差值，high 取整个数组最大差值
	low := 1 << 30
	for i := 0; i+1 < n; i++ {
		if d := nums[i+1] - nums[i]; d < low {
			low = d
		}
	}
	high := nums[n-1] - nums[0]
	// 二分查找：找最小的 mid 使差值不超过 mid 的对数 >= k
	for low < high {
		mid := low + (high-low)/2
		if countPairsLTE(nums, mid) < k {
			low = mid + 1
		} else {
			high = mid
		}
	}
	return low
}
