// 452. Minimum Number of Arrows to Burst Balloons
package sol

import "sort"

// 按区间结束位置排序，贪心：起点大于当前箭位置则加一支箭
func findMinArrowShots(points [][]int) int {
	sort.Slice(points, func(i, j int) bool { return points[i][1] < points[j][1] })
	if len(points) == 0 {
		return 0
	}
	res := 1
	curr := points[0][1]
	for _, p := range points {
		if p[0] > curr {
			res++
			curr = p[1]
		}
	}
	return res
}
