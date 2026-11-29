// 3. Longest Substring Without Repeating Characters
package sol

func lengthOfLongestSubstring(s string) int {
	charMap := map[rune]int{}       // 字符到最近一次下标的映射
	maxLen, start := 0, 0           // 最大长度与窗口起点
	i := 0
	for _, c := range s {
		if pos, ok := charMap[c]; ok && start <= pos {
			// 字符已出现且上次位置在窗口内，起点跳到上次位置的下一位
			start = pos + 1
		} else {
			maxLen = max(maxLen, i-start+1)
		}
		charMap[c] = i // 更新字符映射
		i++
	}
	return maxLen
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}
