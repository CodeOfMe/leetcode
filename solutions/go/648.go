// 648. Replace Words
package sol

import "strings"

// replaceWords 使用集合加速前缀查找，遍历每个单词寻找最短前缀替换
func replaceWords(dictionary []string, sentence string) string {
	s := map[string]bool{}
	for _, d := range dictionary {
		s[d] = true
	}
	words := strings.Fields(sentence)
	for j, w := range words {
		// 检查每个前缀是否在词典中
		for i := 1; i < len(w); i++ {
			if s[w[:i]] {
				words[j] = w[:i]
				break
			}
		}
	}
	return strings.Join(words, " ")
}
