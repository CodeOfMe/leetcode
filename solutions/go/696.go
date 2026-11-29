// 696. Count Binary Substrings
package sol

// 把字符串切成连续相同字符的段，累加相邻段长度的较小值
func countBinarySubstrings(s string) int {
	ans := 0
	prev, cur := 0, 1
	for i := 1; ; i++ {
		if i < len(s) && s[i] == s[i-1] {
			cur++
		} else {
			ans += min696(prev, cur)
			if i == len(s) {
				break
			}
			prev = cur
			cur = 1
		}
	}
	return ans
}

func min696(a, b int) int {
	if a < b {
		return a
	}
	return b
}
