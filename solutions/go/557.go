// 557. Reverse Words in a String III
package sol

// 按空格分词，逐词反转，空格位置保持不变
func reverseWords(s string) string {
	n := len(s)
	var out []byte
	j := 0 // 当前单词起始位置
	for i := 0; i < n; i++ {
		if i == n-1 {
			// 最后一个字符：处理剩余部分并反转
			for k := i; k >= j; k-- {
				out = append(out, s[k])
			}
			return string(out)
		}
		if s[i] == ' ' {
			// 遇到空格：反转当前单词，保留空格
			for k := i - 1; k >= j; k-- {
				out = append(out, s[k])
			}
			out = append(out, ' ')
			j = i + 1
		}
	}
	return string(out)
}
