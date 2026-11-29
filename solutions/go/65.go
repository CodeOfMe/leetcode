// 65. Valid Number
package sol

func isNumber(s string) bool {
	// 首尾去空格后逐字符检查（只认小写 e）
	for len(s) > 0 && s[0] == ' ' {
		s = s[1:]
	}
	for len(s) > 0 && s[len(s)-1] == ' ' {
		s = s[:len(s)-1]
	}
	pointSeen, eSeen, numberSeen, numberAfterE := false, false, false, true
	for i := 0; i < len(s); i++ {
		c := s[i]
		switch {
		case c >= '0' && c <= '9':
			numberSeen, numberAfterE = true, true
		case c == '.':
			if eSeen || pointSeen {
				return false
			}
			pointSeen = true
		case c == 'e':
			if eSeen || !numberSeen {
				return false
			}
			numberAfterE = false
			eSeen = true
		case c == '-' || c == '+':
			if i != 0 && s[i-1] != 'e' {
				return false
			}
		default:
			return false
		}
	}
	return numberSeen && numberAfterE
}
