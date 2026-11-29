// 844. Backspace String Compare
package sol

// construct844 构建新字符串，忽略删除标记 '#'
func construct844(s string) []byte {
	newS := []byte{}
	for i := 0; i < len(s); i++ {
		c := s[i]
		if c == '#' && len(newS) > 0 {
			newS = newS[:len(newS)-1] // 退格
		} else if c != '#' {
			newS = append(newS, c) // 普通字符入栈
		}
	}
	return newS
}

// 比较两个字符串在执行删除操作后是否相等
func backspaceCompare(S string, T string) bool {
	a, b := construct844(S), construct844(T)
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}
