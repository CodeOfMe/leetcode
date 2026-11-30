// 435. Non-overlapping Intervals
package sol

import "sort"

// eraseOverlapIntervals 按结束时间排序后贪心：重叠就移除，否则更新当前终点
func eraseOverlapIntervals(intervals [][]int) int {
	sort.Slice(intervals, func(i, j int) bool {
		return intervals[i][1] < intervals[j][1]
	})

	res := 0
	curr := -1 << 60 // 负无穷，确保第一个区间被选中
	for _, iv := range intervals {
		if curr > iv[0] {
			res++ // 有重叠，增加移除数
		} else {
			curr = iv[1] // 更新当前终点
		}
	}
	return res
}
