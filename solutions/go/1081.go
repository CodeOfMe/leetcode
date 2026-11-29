// 1081. Smallest Subsequence of Distinct Characters
package sol

// 寻找字符串 S 的最短子序列，使其包含 S 中每个不同字符恰好一次（字典序最小）。
func smallestSubsequence(S string) string {
	// last[c] 记录每个字符最后出现的位置
	last := map[byte]int{}
	for i := 0; i < len(S); i++ {
		last[S[i]] = i
	}

	res := "" // 结果字符串
	left := 0 // 左指针

	for len(last) > 0 { // 当 last 不为空时继续循环
		// 找到 last 中最小的索引值
		right := int(^uint(0) >> 1)
		for _, v := range last {
			if v < right {
				right = v
			}
		}

		// 在左区间 [left, right] 内寻找最左侧且不在结果字符串中的最小字符及其索引
		var bestC byte
		bestI := -1
		for i := left; i <= right; i++ {
			if strings1081Contains(res, S[i]) {
				continue // 已在结果中
			}
			if bestI == -1 || S[i] < S[bestI] {
				bestC = S[i]
				bestI = i
			}
		}

		left = bestI + 1 // 更新左指针为当前字符的下一个位置
		res += string(bestC)
		delete(last, bestC) // 从 last 中删除该字符以防止重复使用
	}
	return res
}

func strings1081Contains(s string, c byte) bool {
	for i := 0; i < len(s); i++ {
		if s[i] == c {
			return true
		}
	}
	return false
}
