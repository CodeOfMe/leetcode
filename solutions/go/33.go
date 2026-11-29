// 33. Search in Rotated Sorted Array
package sol

// 二分查找，用三个条件的真值个数决定搜索方向（忠实还原 Python 写法）
func search(nums []int, target int) int {
	l, r := 0, len(nums)-1
	for l <= r {
		mid := (l + r) / 2
		if nums[mid] == target {
			return mid
		}

		// (target<nums[l]) + (nums[l]<=nums[mid]) + (nums[mid]<target) 为真的个数
		cnt := 0
		if target < nums[l] {
			cnt++
		}
		if nums[l] <= nums[mid] {
			cnt++
		}
		if nums[mid] < target {
			cnt++
		}

		if cnt == 2 {
			l = mid + 1
		} else {
			r = mid - 1
		}
	}
	return -1
}
