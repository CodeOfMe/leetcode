// 1033. Moving Stones Until Consecutive
package sol

import "sort"

func numMovesStones(a int, b int, c int) []int {
	// 排序，保证 a <= b <= c
	s := []int{a, b, c}
	sort.Ints(s)
	a, b, c = s[0], s[1], s[2]

	m1 := b - 1 - a // a 与 b 之间的空位数
	m2 := c - b - 1 // b 与 c 之间的空位数

	// 有一侧只差一个空位时，一步即可补齐，最小次数为 1
	if a+2 == b || b+2 == c {
		return []int{1, m1 + m2}
	}

	n1 := 0
	if b-1 > a {
		n1 = 1 // 左侧有空位则需要一次移动
	}
	n2 := 0
	if b+1 < c {
		n2 = 1 // 右侧有空位则需要一次移动
	}
	return []int{n1 + n2, m1 + m2}
}
