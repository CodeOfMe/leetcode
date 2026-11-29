// 1029. Two City Scheduling
package sol

import "sort"

// 按 |A-B| 升序稳定排序，再从差值最大的人开始贪心分配：
// 去 A 更便宜且 A 未满，或 B 已满，则去 A。
func twoCitySchedCost(costs [][]int) int {
	sort.SliceStable(costs, func(i, j int) bool {
		return abs1029(costs[i][0]-costs[i][1]) < abs1029(costs[j][0]-costs[j][1])
	})
	n := len(costs)
	N := n / 2
	a, b, total := 0, 0, 0
	for i := n - 1; i >= 0; i-- { // 反向遍历：优先处理差值大的
		c1, c2 := costs[i][0], costs[i][1]
		if (c1 <= c2 && a < N) || b >= N {
			total += c1
			a++
		} else {
			total += c2
			b++
		}
	}
	return total
}

func abs1029(x int) int {
	if x < 0 {
		return -x
	}
	return x
}
