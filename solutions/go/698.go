// 698. Partition to K Equal Sum Subsets
package sol

import "sort"

func canPartitionKSubsets(nums []int, k int) bool {
	sort.Sort(sort.Reverse(sort.IntSlice(nums))) // 降序排序便于剪枝
	sm := 0
	for _, v := range nums {
		sm += v
	}
	if sm%k != 0 {
		return false
	}
	target := sm / k
	n := len(nums)
	sums := make([]int, k)

	var dfs func(i int) bool
	dfs = func(i int) bool {
		if i == n { // 所有数字都分配完毕
			return true
		}
		for j := 0; j < k; j++ {
			if sums[j]+nums[i] <= target { // 加入后不超过目标和
				sums[j] += nums[i]
				if dfs(i + 1) {
					return true
				}
				sums[j] -= nums[i] // 回溯
			}
		}
		return false
	}
	return dfs(0)
}
