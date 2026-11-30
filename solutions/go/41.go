// 41. First Missing Positive
package sol

import "sort"

func firstMissingPositive(nums []int) int {
	// 排序后从小到大扫描，res 记录当前缺失的最小正整数
	s := append([]int{}, nums...)
	sort.Ints(s)
	res := 1
	for _, num := range s {
		if num == res {
			res += 1
		}
	}
	return res
}
