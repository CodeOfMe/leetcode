// 704. Binary Search
package sol

import "sort"

// 等价于 bisect_left 再判存在性：命中返回下标，否则 -1
func search(nums []int, target int) int {
	i := sort.SearchInts(nums, target)
	if i < len(nums) && nums[i] == target {
		return i
	}
	return -1
}
