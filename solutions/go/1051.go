// 1051. Height Checker
package sol

import "sort"

// heightChecker 比较原数组与排序后数组的不同位置数
func heightChecker(heights []int) int {
	sorted := append([]int{}, heights...)
	sort.Ints(sorted)
	res := 0
	for i := range heights {
		if heights[i] != sorted[i] {
			res++
		}
	}
	return res
}
