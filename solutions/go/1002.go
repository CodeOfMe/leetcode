// 1002. Find Common Characters
package sol

func commonChars(A []string) []string {
	// minCnt[k] = 该字母在所有字符串中的最小出现次数；seenCnt[k] = 出现该字母的字符串数量
	minCnt := make([]int, 26)
	seenCnt := make([]int, 26)
	for i := range minCnt {
		minCnt[i] = 1 << 30
	}

	for _, w := range A {
		freq := make([]int, 26)
		for _, ch := range w {
			freq[ch-'a']++
		}
		for k := 0; k < 26; k++ {
			if freq[k] > 0 {
				if freq[k] < minCnt[k] {
					minCnt[k] = freq[k] // 更新最小出现次数
				}
				seenCnt[k]++ // 记录出现过的字符串数
			}
		}
	}

	res := []string{}
	if len(A) > 0 {
		for k := 0; k < 26; k++ {
			if seenCnt[k] == len(A) {
				// 只出现在所有字符串中的字母，按最小频次加入结果
				for t := 0; t < minCnt[k]; t++ {
					res = append(res, string(rune('a'+k)))
				}
			}
		}
	}
	return res
}
