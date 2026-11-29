// 56. Merge Intervals
package sol
import "sort"

// 按起点排序后线性合并重叠区间
func merge(intervals [][]int) [][]int {
	if len(intervals) == 0 {
		return [][]int{}
	}

	// 按起点排序
	sort.Slice(intervals, func(a, b int) bool {
		return intervals[a][0] < intervals[b][0]
	})

	res := [][]int{}
	for _, interval := range intervals {
		if len(res) == 0 || res[len(res)-1][1] < interval[0] {
			res = append(res, interval) // 结果为空或与上一个不重叠
		} else {
			// 重叠，与上一个合并
			if interval[1] > res[len(res)-1][1] {
				res[len(res)-1][1] = interval[1]
			}
		}
	}
	return res
}

// 57. Insert Interval：插入新区间后复用 merge 逻辑
func insert(intervals [][]int, newInterval []int) [][]int {
	all := append(append([][]int{}, intervals...), newInterval)
	return merge(all)
}
