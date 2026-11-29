// 34. Find First and Last Position of Element in Sorted Array
package sol
import "sort"

// 用二分确定左右边界
func searchRange(nums []int, target int) []int {
	l := sort.Search(len(nums), func(i int) bool { return nums[i] >= target })
	r := sort.Search(len(nums), func(i int) bool { return nums[i] > target }) - 1
	if 0 <= l && l <= r {
		return []int{l, r}
	}
	return []int{-1, -1}
}
