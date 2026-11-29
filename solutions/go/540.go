// 540. Single Element in a Sorted Array
package sol

// 忠实移植 Python 的二分查找：mid 与相邻相等时按 mid 奇偶决定搜索区间，否则即答案。
func singleNonDuplicate(nums []int) int {
	left, right := 0, len(nums)-1
	for left <= right {
		mid := (left + right) / 2
		if mid+1 < len(nums) && nums[mid] == nums[mid+1] {
			if mid%2 == 0 {
				left = mid + 2
			} else {
				right = mid - 1
			}
		} else if mid-1 >= 0 && nums[mid] == nums[mid-1] {
			if mid%2 == 0 {
				right = mid - 2
			} else {
				left = mid + 1
			}
		} else {
			return nums[mid]
		}
	}
	return -1 // 按题意不会到达
}
