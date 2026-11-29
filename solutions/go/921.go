// 921. Minimum Add to Make Parentheses Valid
package sol

// r 记录需补右括号数，l 记录未匹配左括号数
func minAddToMakeValid(s string) int {
	r, l := 0, 0
	for _, c := range s {
		if c == '(' {
			l++ // 左括号入栈
		} else if l > 0 {
			l-- // 栈不空可匹配
		} else {
			r++ // 栈空遇右括号需补
		}
	}
	return r + l
}
