// 91. Decode Ways
package sol

// 计算字符串 s 有多少种解码方法：'1'~'9' 解码为单字母，'10'~'26' 解码为双字母
func numDecodings(s string) int {
	if len(s) == 0 {
		return 0
	}
	// 首字符是 '0' 无法解码
	if s[0] == '0' {
		return 0
	}

	dp1, dp2 := 1, 1 // dp2 表示当前位的解码数
	for i := 1; i < len(s); i++ {
		if s[i] == '0' && (s[i-1] == '0' || s[i-1] >= '3') {
			return 0 // 当前是 '0' 且前一字符非 '1'/'2'，无法解码
		}

		// 判断两步组合 "10"~"26" 是否合法
		two := int(s[i-1]-'0')*10 + int(s[i]-'0')
		var ndp1, ndp2 int
		if s[i] == '0' {
			ndp1, ndp2 = dp2, dp1
		} else if two >= 10 && two <= 26 {
			ndp1, ndp2 = dp2, dp2+dp1
		} else {
			ndp1, ndp2 = dp2, dp2
		}
		dp1, dp2 = ndp1, ndp2
	}

	return dp2
}
