// 875. Koko Eating Bananas
package sol

import "sort"

// minEatingSpeed 二分查找最小吃香蕉速度
func minEatingSpeed(piles []int, h int) int {
	sort.Ints(piles)
	l, r := 1, piles[len(piles)-1]
	for l <= r {
		mid := (l + r) / 2
		// 当前速度下吃完所有香蕉需要的时间
		hh := 0
		for _, p := range piles {
			hh += (p + mid - 1) / mid
		}
		if hh > h {
			l = mid + 1 // 时间超过 H，需要更快
		} else if hh < h {
			r = mid - 1 // 时间少于 H，可以慢一些
		} else {
			return mid // 恰好等于 H，直接返回
		}
	}
	return l
}
