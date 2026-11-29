// 539. Minimum Time Difference
package sol

import (
	"math"
	"sort"
	"strconv"
)

// 忠实移植 Python：把每个时间转分钟，排序后求相邻最小差，并考虑跨午夜。
func getMinute(t string) int {
	h, _ := strconv.Atoi(t[0:2])
	m, _ := strconv.Atoi(t[3:5])
	return h*60 + m
}

func findMinDifference(timePoints []string) int {
	tp := make([]int, len(timePoints))
	for i, t := range timePoints {
		tp[i] = getMinute(t)
	}
	sort.Ints(tp)
	mn := math.MaxInt32
	for i := 0; i < len(tp)-1; i++ {
		d := tp[i+1] - tp[i]
		if d < mn {
			mn = d
		}
		if mn == 0 {
			return 0
		}
	}
	wrap := 1440 + tp[0] - tp[len(tp)-1]
	if wrap < mn {
		return wrap
	}
	return mn
}
