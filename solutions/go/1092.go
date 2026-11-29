// 1092. Shortest Common Supersequence
package sol

// 计算两个字符串的最长公共子序列(LCS)。用长度 DP + 回溯重建，
// 保持与 Python 相同的算法与并列取舍（字符不同时取较长者，等长时优先取 dp[i-1][j]）。
func computeLCS1092(s, t string) string {
	m, n := len(s), len(t)
	dp := make([][]int, m+1)
	for i := range dp {
		dp[i] = make([]int, n+1)
	}
	for i := 1; i <= m; i++ {
		for j := 1; j <= n; j++ {
			if s[i-1] != t[j-1] {
				if dp[i-1][j] > dp[i][j-1] {
					dp[i][j] = dp[i-1][j]
				} else {
					dp[i][j] = dp[i][j-1]
				}
			} else {
				dp[i][j] = dp[i-1][j-1] + 1
			}
		}
	}

	// 回溯重建 LCS 字符串
	lcs := []byte{}
	i, j := m, n
	for i > 0 && j > 0 {
		if s[i-1] == t[j-1] {
			lcs = append(lcs, s[i-1])
			i--
			j--
		} else if dp[i-1][j] >= dp[i][j-1] {
			i-- // 等长时优先上移
		} else {
			j--
		}
	}
	// 反转得到正序 LCS
	for l, r := 0, len(lcs)-1; l < r; l, r = l+1, r-1 {
		lcs[l], lcs[r] = lcs[r], lcs[l]
	}
	return string(lcs)
}

// 返回 str1 与 str2 的最短公共超序列
func shortestCommonSupersequence(str1 string, str2 string) string {
	lcs := computeLCS1092(str1, str2)
	ans := []byte{}
	i, j := 0, 0
	m, n := len(str1), len(str2)

	// 遍历 LCS 中的每个字符 ch
	for k := 0; k < len(lcs); k++ {
		ch := lcs[k]
		for i < m && str1[i] != ch {
			ans = append(ans, str1[i])
			i++
		}
		for j < n && str2[j] != ch {
			ans = append(ans, str2[j])
			j++
		}
		// 添加当前字符 ch，并更新指针 i 和 j
		ans = append(ans, ch)
		i++
		j++
	}
	// 追加剩余部分 str1[i:] 与 str2[j:]
	ans = append(ans, str1[i:]...)
	ans = append(ans, str2[j:]...)
	return string(ans)
}
