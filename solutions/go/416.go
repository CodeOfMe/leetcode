// 416. Partition Equal Subset Sum
package sol

// 判断能否把 nums 分成两个和相等的子集：等价于能否选出若干数凑出总和的一半（0/1 背包）。
func canPartition(nums []int) bool {
	sm := 0
	for _, v := range nums {
		sm += v
	}
	if sm%2 != 0 {
		return false
	}
	sm /= 2

	dp := make([]bool, sm+1)
	dp[0] = true

	for _, num := range nums {
		for j := sm; j >= num; j-- {
			dp[j] = dp[j] || dp[j-num]
		}
	}
	return dp[sm]
}
