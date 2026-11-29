// 209. Minimum Size Subarray Sum
package sol

func minSubArrayLen(target int, nums []int) int {
	// 滑动窗口：l 左指针，res 结果，curr 当前子数组和。
	l, res, curr := 0, len(nums)+1, 0
	for r, num := range nums {
		curr += num
		for curr >= target {
			if r-l+1 < res {
				res = r - l + 1
			}
			curr -= nums[l]
			l++
		}
	}
	if res < len(nums)+1 {
		return res
	}
	return 0
}
