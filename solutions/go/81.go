// 81. Search in Rotated Sorted Array II
package sol

// 含重复元素的旋转有序数组二分查找。
func search(nums []int, target int) bool {
    l, r, n := 0, len(nums)-1, len(nums)
    for l <= r {
        for l+1 < n && nums[l+1] == nums[l] {
            l++
        }
        for r > 0 && nums[r] == nums[r-1] {
            r--
        }
        mid := (l + r) / 2
        if nums[mid] == target {
            return true
        }
        s := 0
        if target < nums[l] {
            s++
        }
        if nums[l] <= nums[mid] {
            s++
        }
        if nums[mid] < target {
            s++
        }
        if s == 2 {
            l = mid + 1
        } else {
            r = mid - 1
        }
    }
    return false
}
