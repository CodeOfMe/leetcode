// 713. Subarray Product Less Than K
package sol

func numSubarrayProductLessThanK(nums []int, k int) int {
	l, res, cur := 0, 0, 1 // 左边界、结果计数、当前累积乘积
	for i := 0; i < len(nums); i++ {
		cur *= nums[i] // 加入当前元素
		for cur >= k && l < i {
			cur /= nums[l] // 收缩左边界
			l++
		}
		if cur < k {
			res += i - l + 1
		}
	}
	return res
}
