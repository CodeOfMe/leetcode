// 966. 元音拼写检查器 (Vowel Spellchecker)
package sol

import "strings"

// spellchecker966 对每个查询返回最接近的正确拼写
func spellchecker966(wordlist []string, queries []string) []string {
	// 原始单词集合
	st := map[string]bool{}
	// cap: 小写 -> 原词；vow: 去元音 -> 原词（保留首个）
	cap := map[string]string{}
	vow := map[string]string{}

	// 构建容错字典
	for _, w := range wordlist {
		newC := strings.ToLower(w)
		newW := toVowel(newC)
		if _, ok := cap[newC]; !ok {
			cap[newC] = w
		}
		if _, ok := vow[newW]; !ok {
			vow[newW] = w
		}
	}

	ans := make([]string, len(queries))
	for i, w := range queries {
		if st[w] || contains(wordlist, w) {
			ans[i] = w // 精确匹配
		} else if v, ok := cap[strings.ToLower(w)]; ok {
			ans[i] = v // 大小写匹配
		} else if v, ok := vow[toVowel(strings.ToLower(w))]; ok {
			ans[i] = v // 元音匹配
		} else {
			ans[i] = "" // 未找到
		}
	}
	return ans
}

// toVowel 把字符串中的元音替换为 '*'
func toVowel(s string) string {
	b := []byte(s)
	for i, c := range b {
		if c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' {
			b[i] = '*'
		}
	}
	return string(b)
}

// contains 判断 wordlist 是否包含 w（等价于集合 st 查询）
func contains(wordlist []string, w string) bool {
	for _, x := range wordlist {
		if x == w {
			return true
		}
	}
	return false
}
