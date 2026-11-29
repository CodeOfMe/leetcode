// 930. Binary Subarrays With Sum
package sol

// 用哈希表记录前缀和出现次数，累加和为 goal 的连续子数组数量
func numSubarraysWithSum(A []int, goal int) int {
	sums := map[int]int{} // 前缀和出现次数
	res, sm := 0, 0
	for _, a := range A {
		sm += a
		extra := 0
		if sm == goal {
			extra = 1
		}
		res += sums[sm-goal] + extra
		sums[sm]++
	}
	return res
}
