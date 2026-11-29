// 152. Maximum Product Subarray
package sol

// maxProduct 使用动态规划求连续子数组的最大乘积。
// 维护以当前元素结尾的最大乘积与最小乘积（负数乘负数可能变大）。
func maxProduct(nums []int) int {
	res := nums[0]
	curMax := nums[0]
	curMin := nums[0]

	for _, num := range nums[1:] {
		// 候选值：单独成段、接在最大/最小乘积后面
		a, b, c := num, curMax*num, curMin*num
		curMax = max(a, b, c)
		curMin = min(a, b, c)
		if curMax > res {
			res = curMax
		}
	}
	return res
}
