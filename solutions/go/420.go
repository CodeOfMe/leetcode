// 420. 强密码检验器
package sol

func imax(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func imin(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func strongPasswordChecker(s string) int {
	n := len(s)
	// 计算缺失的类型数量
	missingType := 3
	hasLower, hasUpper, hasDigit := false, false, false
	for i := 0; i < n; i++ {
		c := s[i]
		if c >= 'a' && c <= 'z' {
			hasLower = true
		}
		if c >= 'A' && c <= 'Z' {
			hasUpper = true
		}
		if c >= '0' && c <= '9' {
			hasDigit = true
		}
	}
	if hasLower {
		missingType--
	}
	if hasUpper {
		missingType--
	}
	if hasDigit {
		missingType--
	}

	change := 0
	one, two := 0, 0
	p := 2
	for p < n {
		if s[p] == s[p-1] && s[p] == s[p-2] { // 三个连续相同字符
			length := 2
			for p < n && s[p] == s[p-1] {
				length++
				p++
			}
			change += length / 3
			if length%3 == 0 {
				one++
			} else if length%3 == 1 {
				two++
			}
		} else {
			p++
		}
	}

	if n < 6 {
		return imax(missingType, 6-n)
	} else if n <= 20 {
		return imax(missingType, change)
	}
	del := n - 20
	change -= imin(del, one)
	change -= imin(imax(del-one, 0), two*2) / 2
	change -= imax(del-one-2*two, 0) / 3
	return del + imax(missingType, change)
}
