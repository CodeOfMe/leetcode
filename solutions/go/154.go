// 154. Find Minimum in Rotated Sorted Array II
package sol

// findMin 寻找旋转排序数组（含重复）中的最小值。
func findMin(nums []int) int {
	l, r := 0, len(nums)-1
	res := nums[0]
	for l <= r {
		// 去除重复的左边界
		for l < r && nums[l] == nums[l+1] {
			l++
		}
		// 去除重复的右边界
		for l < r && nums[r] == nums[r-1] {
			r--
		}

		mid := (l + r) / 2
		if nums[mid] >= nums[0] {
			l = mid + 1
		} else {
			r = mid - 1
			if nums[mid] < res {
				res = nums[mid]
			}
		}
	}
	return res
}
