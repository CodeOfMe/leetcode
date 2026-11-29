// 151. Reverse Words in a String
package sol

import "strings"

// 反转字符串中的单词
func reverseWords(s string) string {
	// 使用 Fields 按空白分割成单词列表（自动去除多余空格），反转后用空格连接
	words := strings.Fields(s)
	for i, j := 0, len(words)-1; i < j; i, j = i+1, j-1 {
		words[i], words[j] = words[j], words[i]
	}
	return strings.Join(words, " ")
}
