// 53. Maximum Subarray
package sol

func maxSubArray(nums []int) int {
	// sm 累计和，mn 最小前缀和，mx 最大子数组和
	sm, mn, mx := 0, 0, -1<<31
	for _, num := range nums {
		sm += num
		if sm-mn > mx {
			mx = sm - mn
		}
		if sm < mn {
			mn = sm
		}
	}
	return mx
}
