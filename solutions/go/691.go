// 691. Stickers to Spell Word
package sol

func minStickers(stickers []string, target string) int {
	cnt := [26]int{}
	for i := 0; i < len(target); i++ {
		cnt[target[i]-'a']++
	}
	res := []int{1<<62 - 1}

	var dfs func(dic [26]int, used, i int)
	dfs = func(dic [26]int, used, i int) {
		if i == len(target) {
			if used < res[0] {
				res[0] = used
			}
			return
		}
		ch := target[i] - 'a'
		if dic[ch] >= cnt[ch] {
			dfs(dic, used, i+1)
		} else if used < res[0]-1 {
			for _, s := range stickers {
				if idxByte691(s, target[i]) {
					for j := 0; j < len(s); j++ {
						dic[s[j]-'a']++
					}
					dfs(dic, used+1, i+1)
					for j := 0; j < len(s); j++ {
						dic[s[j]-'a']--
					}
				}
			}
		}
	}
	dfs([26]int{}, 0, 0)
	if res[0] < 1<<62-1 {
		return res[0]
	}
	return -1
}

// idxByte691 判断字符 c 是否出现在 s 中
func idxByte691(s string, c byte) bool {
	for i := 0; i < len(s); i++ {
		if s[i] == c {
			return true
		}
	}
	return false
}
