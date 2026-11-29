// 792. Number of Matching Subsequences
package sol

import "strings"

// 检查 word 是否是 s 的子序列：在 s 中从前往后依次查找每个字符
func checkSubsequence(s, word string) bool {
	index := 0
	for _, ch := range word {
		found := strings.IndexRune(s[index:], ch) // 从当前 index 起查找该字符
		if found < 0 {
			return false
		}
		index += found + 1
	}
	return true
}

// 统计 words 中有多少字符串是 S 的子序列
func numMatchingSubseq(S string, words []string) int {
	total := 0
	for _, w := range words {
		if checkSubsequence(S, w) {
			total++
		}
	}
	return total
}
