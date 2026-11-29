// 639. Decode Ways II
package sol

const mod int = 1000000007

// numDecodings 计算字符串 s 的数字解码方式数量（'*' 代表 1-9），结果对 1e9+7 取模
func numDecodings(s string) int {
	// 第一个字符为 '0' 无法解码
	if s[0] == '0' {
		return 0
	}

	var dp1, dp2 int64 = 1, 1
	if s[0] == '*' {
		dp2 = 9 // '*' 代表 1-9 共 9 种
	}

	for i := 1; i < len(s); i++ {
		// 当前两字符组合的两位数值（仅当前一字符为数字时有效）
		couple := 0
		if s[i-1] >= '0' && s[i-1] <= '9' {
			couple = int(s[i-1]-'0')*10 + int(s[i]-'0')
		}
		newDp1 := dp2

		switch {
		case s[i] == '0':
			// 前一字符为 '0' 或 >= '3' 时无法组成合法两位
			if s[i-1] == '0' || s[i-1] >= '3' {
				return 0
			}
			if s[i-1] == '*' {
				dp2 = 2 * dp1 % int64(mod)
			} else {
				dp2 = dp1 % int64(mod)
			}
		case s[i] == '*':
			dp2 = dp2 * 9 % int64(mod) // 单独解码 9 种
			switch s[i-1] {
			case '2':
				dp2 = (dp2 + 6*dp1) % int64(mod) // 20-26
			case '1':
				dp2 = (dp2 + 9*dp1) % int64(mod) // 10-19
			case '*':
				dp2 = (dp2 + 15*dp1) % int64(mod) // 组合 15 种
			}
		case couple >= 10 && couple <= 26:
			dp2 = (dp2 + dp1) % int64(mod)
		case s[i-1] == '*' && s[i] <= '6':
			dp2 = (dp2 + 2*dp1) % int64(mod) // 1x 与 2x
		default:
			dp2 = (dp2 + dp1) % int64(mod)
		}
		dp1 = newDp1
	}
	return int(dp2 % int64(mod))
}
