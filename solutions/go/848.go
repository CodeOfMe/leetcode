// 848. Shifting Letters
package sol

// shiftingLetters sm 为从当前位置起的累积偏移量，逐字符前移
func shiftingLetters(s string, shifts []int) string {
	// 初始累积偏移：所有 shift 先对 26 取模再求和取模
	var sm int64 = 0
	for _, x := range shifts {
		sm += int64(x) % 26
	}
	sm %= 26

	res := []byte(s)
	for i := 0; i < len(s); i++ {
		// Go 的 % 对负数结果可为负，这里归一化成非负（对齐 Python）
		m := ((sm % 26) + 26) % 26
		move := int64(s[i]) + m
		if move > 122 {
			move -= 26
		}
		res[i] = byte(move)
		sm -= int64(shifts[i])
	}
	return string(res)
}
