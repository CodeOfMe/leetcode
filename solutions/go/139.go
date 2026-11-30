// 139. Word Break
package sol

// wordBreak 判断给定字符串 s 是否能使用 wordDict 中的单词拼接而成
func wordBreak(s string, wordDict []string) bool {
	// 初始化右边界列表和单词集合
	rightmosts := []int{0}
	words := map[string]bool{}
	for _, w := range wordDict {
		words[w] = true
	}

	// 遍历字符串 s 的每一个可能的结束位置 i
	for i := 1; i <= len(s); i++ {
		// 对于当前结束位置 i，检查之前所有右边界位置 last_index
		for _, lastIndex := range rightmosts {
			// 若子串 s[lastIndex:i] 在单词集合中，则更新右边界列表
			if words[s[lastIndex:i]] {
				rightmosts = append(rightmosts, i)
				if i == len(s) {
					return true // 已到达字符串末尾
				}
				break
			}
		}
	}
	// 未找到满足条件的分割方式
	return false
}
