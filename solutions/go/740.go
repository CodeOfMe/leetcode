// 740. Delete and Earn
package sol

import (
	"sort"
)

// deleteAndEarn 解决删除并获得最大值的问题。
func deleteAndEarn(nums []int) int {
	cnt := map[int]int{} // 统计每个数字的出现次数
	for _, v := range nums {
		cnt[v]++
	}

	// 对 nums 去重并排序
	setMap := map[int]bool{}
	for _, v := range nums {
		setMap[v] = true
	}
	nums = []int{}
	for v := range setMap {
		nums = append(nums, v)
	}
	sort.Ints(nums)

	if len(nums) < 2 {
		// 如果数字少于两个，直接返回第一个数的累积值（空则返回0）
		if len(nums) == 0 {
			return 0
		}
		return nums[0] * cnt[nums[0]]
	}

	n := len(nums)
	dp := make([]int, n)   // 动态规划数组
	maxs := make([]int, n) // 前缀最大值数组

	for i := 0; i < n; i++ {
		dp[i] = nums[i] * cnt[nums[i]] // 计算当前数字累积值并存入dp

		if i >= 2 {
			if nums[i-1] < nums[i]-1 { // 检查是否可以累加
				dp[i] += maxs[i-1]
			} else {
				dp[i] += maxs[i-2]
			}
			maxs[i] = max(dp[i], maxs[i-1]) // 更新最大值数组
		} else if i == 1 {
			if nums[i-1] < nums[i]-1 { // 检查是否可以累加
				dp[i] += dp[i-1]
			}
			maxs[i] = max(dp[i], dp[i-1]) // 更新最大值数组
		} else {
			maxs[i] = dp[i] // 初始化第一个位置的最大值
		}
	}

	// 返回最后两个累积值中的较大者
	return max(dp[n-1], dp[n-2])
}
