// 474. Ones And Zeroes
package sol

type sol474 struct {
	st    []int // 去重字符串的剩余计数
	c0    []int // 每个去重字符串的 0 个数
	c1    []int // 每个去重字符串的 1 个数
	m, n  int
	total int
	res   int
	memo  map[[3]int]bool // (zeros,ones,cnt) 记忆键
}

// DFS：zeros/ones 剩余配额，cnt 已选数量
func (s *sol474) dfs(zeros, ones, cnt int) {
	key := [3]int{zeros, ones, cnt}
	if !s.memo[key] {
		if cnt > s.res {
			s.res = cnt
		}
		if zeros != 0 || ones != 0 {
			for i := 0; i < len(s.st); i++ {
				if s.st[i] != 0 && s.c0[i] <= zeros && s.c1[i] <= ones {
					s.st[i] -= 1
					s.dfs(zeros-s.c0[i], ones-s.c1[i], cnt+1)
					s.st[i] += 1
				}
			}
		}
		s.memo[key] = true
	}
}

func findMaxForm(strs []string, m int, n int) int {
	s := &sol474{m: m, n: n, total: len(strs), memo: map[[3]int]bool{}}
	idx := map[string]int{}
	for _, str := range strs {
		id, ok := idx[str]
		if !ok {
			z, o := 0, 0
			for _, ch := range str {
				if ch == '0' {
					z++
				} else if ch == '1' {
					o++
				}
			}
			id = len(s.st)
			idx[str] = id
			s.st = append(s.st, 0)
			s.c0 = append(s.c0, z)
			s.c1 = append(s.c1, o)
		}
		s.st[id] += 1 // Counter(strs) 的计数
	}
	s.dfs(m, n, 0)
	return s.res
}
