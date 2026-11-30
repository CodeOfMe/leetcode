// 131. Palindrome Partitioning
package sol

// isPal 判断字符串是否回文
func isPal(s string) bool {
	l, r := 0, len(s)-1
	for l < r {
		if s[l] != s[r] {
			return false
		}
		l++
		r--
	}
	return true
}

// partition 忠实移植 Python 的增量构造：q 初始 [[s[0]]]，逐字符扩展
func partition(s string) [][]string {
	n := len(s)
	q := [][]string{{string(s[0])}}

	for i := 1; i < n; i++ {
		var newq [][]string
		for _, arr := range q {
			last := arr[len(arr)-1]
			cur := last + string(s[i])
			// 未到末尾，或 cur 本身回文，则把最后一段合并进 cur
			if i < n-1 || isPal(cur) {
				t := append(append([]string{}, arr[:len(arr)-1]...), cur)
				newq = append(newq, t)
			}
			// 最后一段本身回文，则单独成一项
			if isPal(last) {
				t := append(append([]string{}, arr...), string(s[i]))
				newq = append(newq, t)
			}
		}
		q = newq
	}
	return q
}
