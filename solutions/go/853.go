// 853. Car Fleet
package sol

import "sort"

// carFleet 按位置排序后从最靠近 target 的车开始统计车队数量
func carFleet(target int, position []int, speed []int) int {
	n := len(position)
	if n == 0 {
		return 0
	}
	// pos -> vel，对应 Python 的字典 s
	s := map[int]int{}
	for i := 0; i < n; i++ {
		s[position[i]] = speed[i]
	}
	sort.Ints(position)

	res := 0
	// 从最靠近 target 的车开始，若后车能追上前车则并入同一车队
	for len(position) > 0 {
		cur := position[len(position)-1]
		position = position[:len(position)-1]
		res++
		for len(position) > 0 &&
			float64(s[position[len(position)-1]]-s[cur])*float64(target-cur)/float64(s[cur]) >= float64(cur-position[len(position)-1]) {
			position = position[:len(position)-1]
		}
	}
	return res
}
