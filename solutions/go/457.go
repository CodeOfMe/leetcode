// 457. Circular Array Loop
package sol

// 忠实还原 Python 的"三遍集合传播"思路。
// loops[mode][i] 是下标集合，mode=0 正方向、mode=1 负方向。
// 三遍后若某 i 属于 loops[mode][i] 且不是自环(i != (i+num)%n)，则存在环。
func circularArrayLoop(nums []int) bool {
	n := len(nums)
	pos := make([]map[int]bool, n)
	neg := make([]map[int]bool, n)
	for i := 0; i < n; i++ {
		pos[i] = map[int]bool{}
		neg[i] = map[int]bool{}
	}
	L := func(mode int) []map[int]bool {
		if mode == 0 {
			return pos
		}
		return neg
	}
	for loop := 0; loop < 3; loop++ {
		for i, num := range nums {
			mode := 0
			if num <= 0 {
				mode = 1
			}
			dest := ((i+num)%n + n) % n // 对齐 Python 非负取模
			if loop == 2 && L(mode)[i][i] && i != dest {
				return true
			}
			src := L(mode)[i]
			if len(src) == 0 {
				L(mode)[dest][i] = true
			} else {
				for x := range src { // 快照迭代
					L(mode)[dest][x] = true
				}
			}
		}
	}
	return false
}
