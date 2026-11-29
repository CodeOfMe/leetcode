// 162. Find Peak Element
package sol

import "math"

// findPeakElement 使用二分查找寻找峰值元素的索引。
func findPeakElement(nums []int) int {
	l, r, n := 0, len(nums)-1, len(nums)

	for l <= r {
		mid := (l + r) / 2
		// 处理边界情况，获取前后元素值，越界视为负无穷
		pre, after := math.Inf(-1), math.Inf(-1)
		if mid != 0 {
			pre = float64(nums[mid-1])
		}
		if mid != n-1 {
			after = float64(nums[mid+1])
		}

		cur := float64(nums[mid])
		// 当前元素为峰值返回其索引
		if pre < cur && cur > after {
			return mid
		} else if pre > cur {
			r = mid - 1
		} else {
			l = mid + 1
		}
	}
	return -1
}
