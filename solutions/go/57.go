// 57. Insert Interval
package sol

func insert(intervals [][]int, newInterval []int) [][]int {
	// 先收集完全在左侧的区间，再合并重叠区间，最后拼接右侧
	res := [][]int{}
	n := len(intervals)
	i := 0
	nl, nr := newInterval[0], newInterval[1]
	for ; i < n; i++ {
		it := intervals[i]
		if nr < it[0] {
			break
		} else if it[1] < nl {
			res = append(res, it)
		} else {
			if it[0] < nl {
				nl = it[0]
			}
			if it[1] > nr {
				nr = it[1]
			}
		}
	}
	res = append(res, []int{nl, nr})
	for ; i < n; i++ {
		res = append(res, intervals[i])
	}
	return res
}
