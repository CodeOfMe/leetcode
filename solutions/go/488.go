// 488. Zuma Game
package sol

import "math"

type sol488 struct {
	c map[byte]int // Counter(hand)
}

// DFS：s 当前字符串状态。返回最少步数，无法完成返回 -1
func (s *sol488) dfs(str string) int {
	if len(str) == 0 {
		return 0
	}
	res := math.MaxInt32
	i := 0
	for i < len(str) {
		j := i + 1
		for j < len(str) && str[i] == str[j] {
			j++
		}
		incr := 3 - (j - i)
		if s.c[str[i]] >= incr {
			if incr < 0 {
				incr = 0
			}
			s.c[str[i]] -= incr
			tep := s.dfs(str[:i] + str[j:])
			if tep >= 0 && tep+incr < res {
				res = tep + incr
			}
			s.c[str[i]] += incr
		}
		i = j
	}
	if res != math.MaxInt32 {
		return res
	}
	return -1
}

func findMinStep(board string, hand string) int {
	s := &sol488{c: map[byte]int{}}
	for i := 0; i < len(hand); i++ {
		s.c[hand[i]] += 1
	}
	return s.dfs(board)
}
