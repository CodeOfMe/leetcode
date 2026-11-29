// 1033. Moving Stones Until Consecutive
package sol

import "sort"

func numMovesStones(a int, b int, c int) []int {
	// 将三个数排序，方便后续计算移动次数
	v := []int{a, b, c}
	sort.Ints(v)
	a, b, c = v[0], v[1], v[2]

	m1 := b - 1 - a // a、b 之间的空位数
	m2 := c - b - 1 // b、c 之间的空位数

	if a+2 == b || b+2 == c {
		// 有一侧只差一步就能贴上，最少 1 步
		return []int{1, m1 + m2}
	}

	n1 := 0
	if b-1 > a {
		n1 = 1 // 左侧需要移动的次数
	}
	n2 := 0
	if b+1 < c {
		n2 = 1 // 右侧需要移动的次数
	}
	return []int{n1 + n2, m1 + m2}
}
