// 1078. Occurrences After Bigram
package sol

import "strings"

// 查找给定文本中，紧随在特定单词对 (first, second) 之后的第三个单词
func findOcurrences(text string, first string, second string) []string {
	// 将输入文本按空格分割成列表形式
	words := strings.Split(text, " ")

	// 找到满足 words[i-2]==first 且 words[i-1]==second 的第三词
	res := []string{}
	for i := 2; i < len(words); i++ {
		if words[i-1] == second && words[i-2] == first {
			res = append(res, words[i])
		}
	}
	return res
}
