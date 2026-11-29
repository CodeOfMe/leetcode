// 647. Palindromic Substrings
package sol

// countSubstrings 中心扩展法：以单字符和两字符间隙为中心向两边扩散计数
func countSubstrings(s string) int {
	n := len(s)
	res := 0
	for k := 0; k < n; k++ {
		// 以单个字符为中心
		i, j := k, k
		for i >= 0 && j < n {
			if s[i] == s[j] {
				res++
			} else {
				break
			}
			i--
			j++
		}
		// 以两个字符之间的空隙为中心
		i, j = k, k+1
		for i >= 0 && j < n {
			if s[i] == s[j] {
				res++
			} else {
				break
			}
			i--
			j++
		}
	}
	return res
}
