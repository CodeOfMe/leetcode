// 567. Permutation in String
package sol

// 滑动窗口：cnt 记录窗口与 s1 的字符频率差，全为 0 即 s1 是某窗口排列
func checkInclusion(s1 string, s2 string) bool {
	n1, n2 := len(s1), len(s2)
	if n1 > n2 {
		return false // s1 比 s2 长，不可能
	}
	cnt := [26]int{}
	nonzero := 0 // 非零计数项个数
	// 预处理初始窗口 [0, n1)
	for i := 0; i < n1; i++ {
		a := s1[i] - 'a'
		b := s2[i] - 'a'
		if cnt[a] == 0 {
			nonzero++
		}
		cnt[a]++
		if cnt[a] == 0 {
			nonzero--
		}
		if cnt[b] == 0 {
			nonzero++
		}
		cnt[b]--
		if cnt[b] == 0 {
			nonzero--
		}
	}
	// 滑动窗口检查
	i := 0
	for j := n1; j < n2; j++ {
		if nonzero == 0 {
			return true // 频率一致，找到排列
		}
		in := s2[j] - 'a'
		out := s2[i] - 'a'
		if cnt[in] == 0 {
			nonzero++
		}
		cnt[in]--
		if cnt[in] == 0 {
			nonzero--
		}
		if cnt[out] == 0 {
			nonzero++
		}
		cnt[out]++
		if cnt[out] == 0 {
			nonzero--
		}
		i++
	}
	return nonzero == 0 // 检查最后窗口
}
