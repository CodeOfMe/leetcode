// 462. Minimum Moves to Equal Array Elements II
package sol

import "sort"

// 排序后取中位数 m = nums[(n-1)/2]，答案是所有元素到中位数的距离之和
func minMoves2(nums []int) int {
	sort.Ints(nums)
	m := nums[(len(nums)-1)/2]
	res := 0
	for _, num := range nums {
		if num > m {
			res += num - m
		} else {
			res += m - num
		}
	}
	return res
}
