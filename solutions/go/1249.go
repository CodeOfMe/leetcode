// 1249. Minimum Remove to Make Valid Parentheses
package sol

// 两遍扫描：第一遍正序丢多余右括号，第二遍对反转串丢多余左括号；每遍后反转结果
func minRemoveToMakeValid(s string) string {
	l, r := byte('('), byte(')')
	for pass := 0; pass < 2; pass++ {
		var res []byte
		b := 0
		for i := 0; i < len(s); i++ {
			c := s[i]
			if c == r && b <= 0 {
				continue
			}
			if c == l {
				b++
			}
			if c == r {
				b--
			}
			res = append(res, c)
		}
		// 反转 res 作为下一遍输入
		for i, j := 0, len(res)-1; i < j; i, j = i+1, j-1 {
			res[i], res[j] = res[j], res[i]
		}
		s = string(res)
		l, r = r, l
	}
	return s
}
