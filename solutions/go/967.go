// 967. 连续差相同的数字 (Numbers With Same Consecutive Differences)
package sol

// numsSameConsecDiff967 返回所有相邻两位差为 K 的长度为 N 的数字
func numsSameConsecDiff967(n int, k int) []int {
	// 初始集合包含 0 到 9
	q := map[int]bool{}
	for i := 0; i < 10; i++ {
		q[i] = true
	}

	for step := 0; step < n-1; step++ { // 遍历 N-1 次构造长度为 N 的数
		nw := map[int]bool{}
		for num := range q {
			last := num % 10
			if num != 0 && 0 <= last+k && last+k <= 9 {
				nw[num*10+last+k] = true
			}
			if num != 0 && 0 <= last-k && last-k <= 9 {
				nw[num*10+last-k] = true
			}
		}
		q = nw
	}

	res := make([]int, 0, len(q))
	for num := range q {
		res = append(res, num)
	}
	return res
}
