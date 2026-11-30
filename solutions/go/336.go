// 336. Palindrome Pairs
package sol

func reverseStr(s string) string {
	b := []byte(s)
	for i, j := 0, len(b)-1; i < j; i, j = i+1, j-1 {
		b[i], b[j] = b[j], b[i]
	}
	return string(b)
}

func palindromePairs(words []string) [][]int {
	// 建立单词 -> 下标映射（后出现者覆盖，等价 Python 字典推导）
	index := map[string]int{}
	for i, w := range words {
		index[w] = i
	}

	res := [][]int{}
	for i, w := range words {
		for j := 0; j <= len(w); j++ {
			pre, suf := w[:j], w[j:]
			// 前半是回文：反转后半查表
			if reverseStr(pre) == pre {
				rsuf := reverseStr(suf)
				if rsuf != w {
					if k, ok := index[rsuf]; ok {
						res = append(res, []int{k, i})
					}
				}
			}
			// 后半是回文且不是整个串：反转前半查表
			if j != len(w) && reverseStr(suf) == suf {
				rpre := reverseStr(pre)
				if rpre != w {
					if k, ok := index[rpre]; ok {
						res = append(res, []int{i, k})
					}
				}
			}
		}
	}
	return res
}
