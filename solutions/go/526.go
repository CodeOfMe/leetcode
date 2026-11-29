// 526. Beautiful Arrangement
package sol

// 忠实移植 Python 的带记忆化搜索。剩余数字集合等价于位掩码 mask，且 N = popcount(mask)，
// 用 dp[mask] 记忆等价状态。
type arrangementSolver struct {
	n      int
	dp     []int
	filled []int
}

func (s *arrangementSolver) solve(mask int) int {
	N := 0
	for b := 0; b < s.n; b++ {
		if mask&(1<<b) != 0 {
			N++
		}
	}
	if N == 1 {
		return 1
	}
	if s.filled[mask] == 1 {
		return s.dp[mask]
	}
	s.filled[mask] = 1
	ans := 0
	for j := 0; j < s.n; j++ {
		num := j + 1
		if mask&(1<<j) == 0 {
			continue
		}
		if num%N == 0 || N%num == 0 {
			ans += s.solve(mask ^ (1 << j))
		}
	}
	s.dp[mask] = ans
	return ans
}

func countArrangement(n int) int {
	s := &arrangementSolver{n: n, dp: make([]int, 1<<n), filled: make([]int, 1<<n)}
	return s.solve((1 << n) - 1)
}
