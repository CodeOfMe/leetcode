// 920. Number of Music Playlists
package sol

const MOD_920 int = 1000000007

// 自顶向下的记忆化搜索：dp[i][j] 表示还放 i 首歌、已用 j 种歌的方案数
type memoKey struct{ i, j int }

type mpSolver struct {
	N, K, L int
	memo    map[memoKey]int
}

func (s *mpSolver) dp(i, j int) int {
	if i == 0 {
		return 1 // 与 Python 一致：i 为 0 时返回 1
	}
	k := memoKey{i, j}
	if v, ok := s.memo[k]; ok {
		return v
	}
	mj := j - s.K
	if mj < 0 {
		mj = 0 // max(j-K, 0)
	}
	r := (s.dp(i-1, j-1)*(s.N-j+1) + s.dp(i-1, j)*mj) % MOD_920
	s.memo[k] = r
	return r
}

func numMusicPlaylists(N int, L int, K int) int {
	s := &mpSolver{N: N, K: K, L: L, memo: map[memoKey]int{}}
	return s.dp(L, N)
}
