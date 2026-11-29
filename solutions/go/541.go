// 541. Reverse String II
package sol

// 忠实移植 Python：每 2k 个字符一段，反转段内前 k 个字符（不足则全部反转）。
func reverseStr541(s string, k int) string {
	n := len(s)
	runes := []byte(s)
	for i := 0; i < n; i += 2 * k {
		l := i
		r := i + k - 1
		if r > n-1 {
			r = n - 1
		}
		for l < r {
			runes[l], runes[r] = runes[r], runes[l]
			l++
			r--
		}
	}
	return string(runes)
}
