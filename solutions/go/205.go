// 205. Isomorphic Strings
package sol

// isIsomorphic 判断两个字符串是否同构（双向一一对应）
func isIsomorphic(s string, t string) bool {
	// 判断两个字符串长度是否相等
	if len(s) != len(t) {
		return false
	}

	// 用两张映射表对应 Python 的字典 dic 与其 values
	s2t := map[byte]byte{}
	t2s := map[byte]byte{}

	for i := 0; i < len(s); i++ {
		a, b := s[i], t[i]
		_, aOK := s2t[a]
		_, bOK := t2s[b]
		if !aOK && !bOK {
			// 当前字符没有映射且目标字符未被使用，建立对应关系
			s2t[a] = b
			t2s[b] = a
		} else if s2t[a] != b {
			// 已有映射但不匹配，返回 false
			return false
		}
	}

	return true // 完成遍历，返回 true
}
