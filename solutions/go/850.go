// 850. Rectangle Area II
package sol

import "sort"

type event850 [4]int64

// rectangleArea 扫描线：按 y 处理矩形上下边界事件，count 维护 x 区间覆盖次数
func rectangleArea(rectangles [][]int) int {
	// 收集所有 x 边界点，外加 0，排序去重
	xs := []int64{0}
	for _, r := range rectangles {
		xs = append(xs, int64(r[0]), int64(r[2]))
	}
	sort.Slice(xs, func(i, j int) bool { return xs[i] < xs[j] })
	un := xs[:0]
	for i, v := range xs {
		if i == 0 || v != xs[i-1] {
			un = append(un, v)
		}
	}
	xs = un

	xidx := func(v int64) int {
		return sort.Search(len(xs), func(i int) bool { return xs[i] >= v })
	}

	count := make([]int, len(xs))

	// 事件 {y, x1, x2, sig}
	L := make([]event850, 0, 2*len(rectangles))
	for _, r := range rectangles {
		L = append(L, event850{int64(r[1]), int64(r[0]), int64(r[2]), 1})
		L = append(L, event850{int64(r[3]), int64(r[0]), int64(r[2]), -1})
	}
	sort.Slice(L, func(i, j int) bool {
		for k := 0; k < 4; k++ {
			if L[i][k] != L[j][k] {
				return L[i][k] < L[j][k]
			}
		}
		return false
	})

	const MOD int64 = 1000000007
	var curY, curXSum, area int64 = 0, 0, 0
	for _, ev := range L {
		y, x1, x2 := ev[0], ev[1], ev[2]
		sig := int(ev[3])
		area = (area + (y-curY)%MOD*(curXSum%MOD)) % MOD
		curY = y

		i1, i2 := xidx(x1), xidx(x2)
		for i := i1; i < i2; i++ {
			count[i] += sig
		}

		curXSum = 0
		for i := 0; i+1 < len(xs); i++ {
			if count[i] != 0 {
				curXSum += xs[i+1] - xs[i]
			}
		}
	}
	return int(area)
}
