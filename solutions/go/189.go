// 189. Rotate Array
package sol

// 原地右旋 k 位（等价于 Python 的 nums[-n:]+nums[:-n]），用三次反转实现
func rotate(nums []int, k int) {
    n := k % len(nums)
    reverse(nums, 0, len(nums)-1)
    reverse(nums, 0, n-1)
    reverse(nums, n, len(nums)-1)
}

func reverse(a []int, l, r int) {
    for l < r {
        a[l], a[r] = a[r], a[l]
        l++
        r--
    }
}
