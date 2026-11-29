// 475. Heaters
package sol

import "sort"

// 对供暖器排序后，对每个房屋二分查找最近的供暖器，取最大半径
func findRadius(houses []int, heaters []int) int {
	sort.Ints(heaters)
	r := 0
	for _, h := range houses {
		// bisect_left：第一个 >= h 的位置
		ind := sort.SearchInts(heaters, h)
		if ind == len(heaters) {
			if d := h - heaters[len(heaters)-1]; d > r {
				r = d
			}
		} else if ind == 0 {
			if d := heaters[0] - h; d > r {
				r = d
			}
		} else {
			d1 := heaters[ind] - h
			d2 := h - heaters[ind-1]
			d := d1
			if d2 < d {
				d = d2
			}
			if d > r {
				r = d
			}
		}
	}
	return r
}
