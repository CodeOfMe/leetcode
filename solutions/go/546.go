// 546. Remove Boxes
package sol

// 忠实移植 Python 的三维记忆化 DP。memo 大小 n^3（LeetCode 约束 n<=100）。
type dpState546 struct {
	memo  [][][]int
	done  [][][]bool
	arr   []int
}

func (s *dpState546) dp(i, j, k int) int {
	if i > j {
		return 0
	}
	if s.done[i][j][k] {
		return s.memo[i][j][k]
	}
	i0 := i
	m := i
	for m+1 <= j && s.arr[m+1] == s.arr[i] {
		m++
	}
	i = m
	k = k + m - i0
	ans := s.dp(i+1, j, 0) + (k+1)*(k+1)
	for m2 := i + 1; m2 <= j; m2++ {
		if s.arr[i] == s.arr[m2] {
			cand := s.dp(i+1, m2-1, 0) + s.dp(m2, j, k+1)
			if cand > ans {
				ans = cand
			}
		}
	}
	s.done[i][j][k] = true
	s.memo[i][j][k] = ans
	return ans
}

func removeBoxes(boxes []int) int {
	n := len(boxes)
	if n == 0 {
		return 0
	}
	memo := make([][][]int, n)
	done := make([][][]bool, n)
	for i := 0; i < n; i++ {
		memo[i] = make([][]int, n)
		done[i] = make([][]bool, n)
		for j := 0; j < n; j++ {
			memo[i][j] = make([]int, n)
			done[i][j] = make([]bool, n)
		}
	}
	s := &dpState546{memo: memo, done: done, arr: boxes}
	return s.dp(0, n-1, 0)
}
