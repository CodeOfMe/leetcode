// 851. Loud and Rich
package sol

// loudAndRich 邻接表 edges[p] 存所有比 p 富有的人，DFS + 记忆化
func loudAndRich(richer [][]int, quiet []int) []int {
	n := len(quiet)
	edges := make([][]int, n)
	memo := make([]int, n)
	res := make([]int, n)
	for i := range memo {
		memo[i] = -1
		res[i] = i
	}
	for _, rp := range richer {
		r, p := rp[0], rp[1]
		edges[p] = append(edges[p], r)
	}

	var explore func(i int) int
	explore = func(i int) int {
		if memo[i] != -1 {
			return memo[i]
		}
		curMin := i
		for _, v := range edges[i] {
			cur := explore(v)
			if quiet[cur] < quiet[curMin] {
				curMin = cur
			}
		}
		res[i] = curMin
		memo[i] = curMin
		return curMin
	}

	for i := 0; i < n; i++ {
		explore(i)
	}
	return res
}
