// 472. Concatenated Words
package sol

// 递归检查 w 能否由集合 st 中的其它单词拼接而成（忠实还原 Python 的 check）
func checkConcat(w string, st map[string]bool) bool {
	if st[w] {
		return true
	}
	for i := 1; i < len(w); i++ {
		if st[w[:i]] && checkConcat(w[i:], st) {
			return true
		}
	}
	return false
}

func findAllConcatenatedWordsInADict(words []string) []string {
	wSet := map[string]bool{}
	for _, w := range words {
		wSet[w] = true
	}
	res := []string{}
	for _, w := range words {
		delete(wSet, w) // 移除当前单词
		if checkConcat(w, wSet) {
			res = append(res, w)
		}
		wSet[w] = true // 加回集合
	}
	return res
}
