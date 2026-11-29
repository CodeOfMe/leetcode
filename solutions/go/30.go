// 30. Substring with Concatenation of All Words
package sol

// 对每个起点，按单词长度切片，逐个匹配词频表，全部匹配则记录起点
func findSubstring(s string, words []string) []int {
	res := []int{}
	if len(s) == 0 || len(words) == 0 {
		return res
	}

	// 统计每个单词出现次数
	cnt := map[string]int{}
	for _, w := range words {
		cnt[w]++
	}

	lWord := len(words[0])
	lWords := lWord * len(words)
	cntWords := len(words)

	for i := 0; i+lWords <= len(s); i++ {
		cur := map[string]int{}
		for k, v := range cnt {
			cur[k] = v
		}
		j := i
		for _ = range cntWords {
			w := s[j : j+lWord]
			if c, ok := cur[w]; ok {
				// 计数为 1 时移除该键，否则减一
				if c == 1 {
					delete(cur, w)
				} else {
					cur[w] = c - 1
				}
			} else {
				break
			}
			j += lWord
		}
		if len(cur) == 0 {
			res = append(res, i)
		}
	}
	return res
}
