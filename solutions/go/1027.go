// 1027. Longest Arithmetic Subsequence
package sol

// dp[j][diff] 为以 A[j] 结尾、公差为 diff 的最长等差子序列长度（不含首项，最后 +1）
func longestArithSeqLength(A []int) int {
	n := len(A)
	dp := make([]map[int]int, n)
	for i := range dp {
		dp[i] = map[int]int{}
	}
	best := 0
	for i := 0; i < n; i++ {
		for j := i + 1; j < n; j++ {
			diff := A[j] - A[i]
			cand := dp[i][diff] + 1
			if cand > dp[j][diff] {
				dp[j][diff] = cand
			}
			if dp[j][diff] > best {
				best = dp[j][diff]
			}
		}
	}
	return best + 1
}
