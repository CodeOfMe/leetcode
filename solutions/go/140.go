// 140. Word Break II
package sol

// wordBreak 判断字符串 s 是否可以被 wordDict 分割，并返回所有可能的分割方式
func wordBreak(s string, wordDict []string) []string {
	words := map[string]bool{}
	for _, w := range wordDict {
		words[w] = true
	}
	n := len(s)

	// 判断给定字符串是否可被字典中的单词分割
	breakable := func() bool {
		rightmosts := []int{0}
		for i := 1; i <= n; i++ {
			for _, lastIndex := range rightmosts {
				if words[s[lastIndex:i]] {
					rightmosts = append(rightmosts, i)
					if i == n {
						return true
					}
					break
				}
			}
		}
		return false
	}

	// 使用队列进行广度优先搜索，状态为 (seq, i)
	type state struct {
		seq string
		i   int
	}
	q := []state{{"", 0}}
	res := []string{}

	if breakable() {
		for j := 1; j <= n; j++ {
			// new 初始为 q 的拷贝
			newq := make([]state, len(q))
			copy(newq, q)
			for _, st := range q {
				if words[s[st.i:j]] {
					// seq 与单词用空格拼接；seq 为空则直接是单词
					 joined := s[st.i:j]
					if st.seq != "" {
						joined = st.seq + " " + s[st.i:j]
					}
					if j == n {
						res = append(res, joined)
					} else {
						newq = append(newq, state{joined, j})
					}
				}
			}
			q = newq
		}
	}
	return res
}
