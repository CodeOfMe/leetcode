// 5. Longest Palindromic Substring
package sol

func longestPalindrome(s string) string {
	n := len(s)
	bl, br, best := 0, 0, -1 // 最优回文的区间 [bl, br)

	// 检查并扩展回文子串的辅助函数：从 (l,r) 向两边扩张，返回半开区间
	check := func(l, r int) (int, int) {
		for l >= 0 && r < n && s[l] == s[r] {
			l--
			r++
		}
		return l + 1, r
	}

	// 构建所有可能的奇数长度回文子串
	for i := 0; i < n; i++ {
		l, r := check(i, i)
		if r-l > best {
			best = r - l
			bl, br = l, r
		}
	}
	// 构建所有可能的偶数长度回文子串（仅当相邻两字符相等）
	for i := 0; i+1 < n; i++ {
		if s[i] == s[i+1] {
			l, r := check(i, i+1)
			if r-l > best {
				best = r - l
				bl, br = l, r
			}
		}
	}
	if best < 0 {
		return ""
	}
	return s[bl:br] // 返回最长的回文子串
}
