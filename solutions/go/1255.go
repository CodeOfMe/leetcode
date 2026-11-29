// 1255. Maximum Score Words Formed by Letters
package sol

// 回溯 DFS：每个单词跳过或选取（剩余字母足够时）；use 为空或单词耗尽即停
func maxScoreWords(words []string, letters string, score []int) int {
	use := [26]int{}
	for i := 0; i < len(letters); i++ {
		use[letters[i]-'a']++
	}
	var dfs func(use [26]int, i int) int
	dfs = func(use [26]int, i int) int {
		any := false
		for k := 0; k < 26; k++ {
			if use[k] > 0 {
				any = true
				break
			}
		}
		if !any || i >= len(words) {
			return 0
		}
		skip := dfs(use, i+1)
		take := 0
		need := use
		formable := true
		sc := 0
		for j := 0; j < len(words[i]); j++ {
			k := words[i][j] - 'a'
			if need[k] == 0 {
				formable = false
				break
			}
			need[k]--
			sc += score[k]
		}
		if formable {
			take = sc + dfs(need, i+1)
		}
		return max(skip, take)
	}
	return dfs(use, 0)
}
