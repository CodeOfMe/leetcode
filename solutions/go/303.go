// 303. Range Sum Query - Immutable
package sol

// NumArray 前缀和：构造时原地累加，SumRange 做差 O(1)。
type NumArray struct {
	nums []int
}

// Constructor 用前缀和原地构造。
func Constructor303(nums []int) *NumArray {
	for i := 1; i < len(nums); i++ {
		nums[i] += nums[i-1]
	}
	return &NumArray{nums: nums}
}

// SumRange 返回区间 [i, j] 的和。
func (a *NumArray) SumRange(i int, j int) int {
	if i == 0 {
		return a.nums[j]
	}
	return a.nums[j] - a.nums[i-1]
}
