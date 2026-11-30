// 424. 替换后的最长重复字符
package sol

func characterReplacement(s string, k int) int {
	// 初始化计数数组、起始位置和结束位置
	dic := make([]int, 26)
	start := 0
	end := 0
	for end = 1; end <= len(s); end++ {
		dic[s[end-1]-'A']++
		// 求当前窗口中出现次数最多的字符的计数
		mx := 0
		for _, v := range dic {
			if v > mx {
				mx = v
			}
		}
		// 如果当前窗口需要替换的字符数超过 k，则缩小窗口
		if end-start-mx > k {
			dic[s[start]-'A']--
			start++
		}
	}
	// 结束位置减去起始位置即为最大长度
	return end - start
}
