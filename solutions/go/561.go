// 561. Array Partition I
package sol

import "sort"

// 排序后每对取较小者求和：即取排序后偶数下标元素之和
func arrayPairSum(nums []int) int {
	sort.Ints(nums)
	sum := 0
	for i := 0; i < len(nums); i += 2 {
		sum += nums[i] // 每对中的较小者
	}
	return sum
}
