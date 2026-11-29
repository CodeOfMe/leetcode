// 720. Longest Word in Dictionary
package sol

import "sort"

// 给定字符串列表，找出由列表中的有效前缀组成的最长字符串。
// 按 (-长度, 字典序) 排序后，检查每个词的所有真前缀是否都在集合中。
func longestWord(words []string) string {
	wordSet := map[string]bool{}
	for _, w := range words {
		wordSet[w] = true
	}

	sorted := append([]string{}, words...)
	sort.Slice(sorted, func(i, j int) bool {
		if len(sorted[i]) != len(sorted[j]) {
			return len(sorted[i]) > len(sorted[j]) // 长度降序
		}
		return sorted[i] < sorted[j] // 字典序升序
	})

	for _, w := range sorted {
		ok := true
		// 检查 w 的所有真前缀是否都在集合中
		for i := 1; i < len(w); i++ {
			if !wordSet[w[:i]] {
				ok = false
				break
			}
		}
		if ok {
			return w
		}
	}
	return ""
}
