// 434. Number of Segments in a String
package sol

// countSegments 统计由空格分隔的单词个数，等价于 Python 的 len(s.split())
func countSegments(s string) int {
	res := 0
	inWord := false
	for i := 0; i < len(s); i++ {
		if s[i] == ' ' {
			inWord = false
		} else if !inWord {
			inWord = true
			res++
		}
	}
	return res
}
