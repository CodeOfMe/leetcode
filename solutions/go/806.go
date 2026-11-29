// 806. Number of Lines To Write String
package sol

func numberOfLines(widths []int, s string) []int {
	left := 0
	lines := 1
	for k := 0; k < len(s); k++ {
		w := widths[s[k]-'a']
		if left+w <= 100 {
			left += w
		} else {
			lines++
			left = w
		}
	}
	return []int{lines, left}
}
