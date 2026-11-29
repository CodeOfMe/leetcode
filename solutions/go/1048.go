// 1048. Longest String Chain
package sol

import "sort"

// 前驱图 + DFS + memo。先按长度排序以便后继先算。
func longestStrChain(words []string) int {
	sort.Slice(words, func(i, j int) bool { return len(words[i]) < len(words[j]) })

	isPred := func(a, b string) bool { // a 是 b 的前驱（b 删一个字符 == a）
		if len(a)+1 != len(b) {
			return false
		}
		i, j, diff := 0, 0, 0
		for i < len(a) && j < len(b) {
			if a[i] == b[j] {
				i++
				j++
			} else {
				diff++
				if diff > 1 {
					return false
				}
				j++
			}
		}
		return true
	}

	memo := map[string]int{}
	var dfs func(string) int
	dfs = func(w string) int {
		if v, ok := memo[w]; ok {
			return v
		}
		best := 1
		for _, v := range words {
			if isPred(w, v) {
				if c := 1 + dfs(v); c > best {
					best = c
				}
			}
		}
		memo[w] = best
		return best
	}

	ans := 0
	for _, w := range words {
		if c := dfs(w); c > ans {
			ans = c
		}
	}
	return ans
}
