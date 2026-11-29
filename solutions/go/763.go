// 763. Partition Labels
package sol

// 忠实还原 Python 思路：每次找最小的 i，使前缀 S[:i] 的字符集与剩余 S[i:] 的字符集无交集。
func partitionLabels(S string) []int {
	sizes := []int{}
	n := len(S)
	start := 0
	for start < n {
		i := 1
		for {
			seen := [26]bool{}
			overlap := false
			for k := start; k < start+i; k++ {
				seen[S[k]-'a'] = true
			}
			for k := start + i; k < n; k++ {
				if seen[S[k]-'a'] {
					overlap = true
					break
				}
			}
			if !overlap {
				break
			}
			i++
		}
		sizes = append(sizes, i)
		start += i
	}
	return sizes
}
