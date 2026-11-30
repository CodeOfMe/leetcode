// 392. Is Subsequence
package sol

import "strings"

func isSubsequence(s string, t string) bool {
	index := -1 // 记录当前字符在 t 中的索引位置
	for _, r := range s {
		ch := string(r)
		// 在 t 中从 index+1 的位置开始寻找 ch，若找到则更新 index
		found := strings.Index(t[index+1:], ch)
		if found == -1 {
			return false // 若未找到，则返回 false
		}
		index = index + 1 + found
	}
	// 如果 s 的所有字符都在 t 中按顺序出现过，则返回 true
	return true
}
