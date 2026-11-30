// 279. Perfect Squares
package sol

import "math"

// numSquares 忠实还原 Python 的集合式 BFS：当前边界集合每个和加上所有平方数得到下一层，
// 去掉已出现的值。用 map 模拟集合，并只保留不超过 n 的和（剪枝）。
func numSquares(n int) int {
	if n <= 0 {
		return 0
	}
	rootN := int(math.Sqrt(float64(n)))
	for (rootN+1)*(rootN+1) <= n {
		rootN++
	}
	for rootN*rootN > n {
		rootN--
	}

	coins := map[int]bool{}
	q := map[int]bool{}
	for i := 1; i <= rootN; i++ {
		coins[i*i] = true
		q[i*i] = true
	}
	seen := map[int]bool{}
	for k := range q {
		seen[k] = true
	}

	move := 1
	for len(q) > 0 {
		if q[n] {
			return move
		}
		nxt := map[int]bool{}
		for sm := range q {
			for c := range coins {
				v := sm + c
				if v > n {
					continue // 超过 n 永远凑不出，剪枝
				}
				if v == n {
					return move + 1
				}
				if !seen[v] {
					seen[v] = true
					nxt[v] = true
				}
			}
		}
		q = nxt
		move++
	}
	return move // 四平方和定理保证 move <= 4
}
