// 560. Subarray Sum Equals K
package sol

// 前缀和 + 哈希计数：统计 sm - k 出现过的次数即为满足条件的子数组数
func subarraySum(nums []int, k int) int {
	sums := map[int]int{}
	res, sm := 0, 0
	for i := 0; i < len(nums); i++ {
		sums[sm]++ // 记录当前前缀和出现次数
		sm += nums[i]
		if c, ok := sums[sm-k]; ok {
			res += c
		}
	}
	return res
}
