// 804. Unique Morse Code Words
package sol

func uniqueMorseRepresentations(words []string) int {
	letters := []string{".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."}
	dic := map[string]bool{}
	for _, word := range words {
		// 把单词逐字母映射成摩尔斯码拼接
		code := ""
		for k := 0; k < len(word); k++ {
			code += letters[word[k]-'a']
		}
		dic[code] = true
	}
	return len(dic)
}
