// 58. Length of Last Word
package sol

func lengthOfLastWord(s string) int {
	if len(s) == 0 {
		return 0
	}
	count, prevCount := 0, 0
	for _, letter := range s {
		if count > 0 {
			prevCount = count // 记录前一个单词长度
		}
		if letter == ' ' {
			count = 0
			continue
		}
		count++
	}
	if count > 0 {
		return count
	}
	return prevCount
}
