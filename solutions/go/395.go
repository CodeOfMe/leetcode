// 395. Longest Substring with At Least K Repeating Characters
package sol

// longestSubstring 递归实现：在子串 [lo, hi) 上求满足条件的最长子串长度
func longestSubstring(s string, k int) int {
	return solve(s, 0, len(s), k)
}

func solve(s string, lo, hi, k int) int {
	length := hi - lo
	// 统计每个字符在当前子串中的出现次数
	count := [26]int{}
	for i := lo; i < hi; i++ {
		count[s[i]-'a']++
	}

	// 获取所有出现次数小于 k 的字符的位置索引，包括首尾位置
	br := []int{lo - 1}
	for i := lo; i < hi; i++ {
		if count[s[i]-'a'] < k {
			br = append(br, i)
		}
	}
	br = append(br, hi)

	// 如果分割后的子串只有一个，则返回原字符串长度；
	// 否则递归计算每个子串的最大满足条件的长度并取最大值
	if len(br) == 2 {
		return length
	}
	best := 0
	for i := 1; i < len(br); i++ {
		sub := solve(s, br[i-1]+1, br[i], k)
		if sub > best {
			best = sub
		}
	}
	return best
}
