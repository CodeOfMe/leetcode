// 436. Find Right Interval
package sol

import "sort"

// binarySearch 在按起点排序的数组 [l, r] 内二分查找第一个起点 >= x 的位置，返回原索引
func binarySearch(sorted [][2]int, l, r, x int) int {
	found := -1
	for l <= r {
		mid := (l + r) / 2
		if sorted[mid][0] >= x {
			r = mid - 1
			found = mid
		} else {
			l = mid + 1
		}
	}
	if found == -1 {
		return -1
	}
	return sorted[found][1]
}

// findRightInterval 记录(起点,原索引)按起点排序，对每个区间二分查找右区间
func findRightInterval(intervals [][]int) []int {
	n := len(intervals)
	res := make([]int, n)
	sorted := make([][2]int, n)
	for i := 0; i < n; i++ {
		sorted[i] = [2]int{intervals[i][0], i}
	}
	sort.Slice(sorted, func(i, j int) bool { return sorted[i][0] < sorted[j][0] })
	for i := 0; i < n; i++ {
		x := intervals[sorted[i][1]][1] // 当前区间终点
		res[sorted[i][1]] = binarySearch(sorted, i+1, n-1, x)
	}
	return res
}
