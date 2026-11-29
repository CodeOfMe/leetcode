// 791. Custom Sort String
package sol

// 按 S 给出的顺序重排 T；T 中不在 S 里的字符任意顺序附加在末尾
func customSortString(S string, T string) string {
	c := map[byte]int{} // 统计 T 中每个字符出现次数
	for i := 0; i < len(T); i++ {
		c[T[i]]++
	}
	t := map[byte]bool{}
	for i := 0; i < len(T); i++ {
		t[T[i]] = true
	}
	t2 := map[byte]bool{}
	for i := 0; i < len(S); i++ {
		t2[S[i]] = true
	}
	used := map[byte]bool{}

	var res []byte
	// 按 S 中字符顺序输出（去重：同一字符只输出一次）
	for i := 0; i < len(S); i++ {
		ch := S[i]
		if t[ch] && !used[ch] {
			used[ch] = true
			for k := 0; k < c[ch]; k++ {
				res = append(res, ch)
			}
		}
	}
	// 附加 T 中未出现在 S 里的字符
	for i := 0; i < len(T); i++ {
		ch := T[i]
		if !t2[ch] && !used[ch] {
			used[ch] = true
			for k := 0; k < c[ch]; k++ {
				res = append(res, ch)
			}
		}
	}
	return string(res)
}
