// 32. Longest Valid Parentheses
package sol

// 栈存索引：右括号匹配成功则出栈，否则入栈当前索引；最后加哨兵算相邻间隔
func longestValidParentheses(s string) int {
	stack := []int{}
	for i := 0; i < len(s); i++ {
		if s[i] == ')' && len(stack) > 0 && s[stack[len(stack)-1]] == '(' {
			stack = stack[:len(stack)-1] // 匹配成功，出栈
		} else {
			stack = append(stack, i) // 入栈当前索引或左括号
		}
	}

	// 在栈中添加哨兵 -1 和字符串长度，方便计算间隔
	full := []int{-1}
	full = append(full, stack...)
	full = append(full, len(s))

	mx := 0
	for i := 0; i+1 < len(full); i++ {
		if full[i+1]-full[i]-1 > mx {
			mx = full[i+1] - full[i] - 1
		}
	}

	if len(full) > 2 {
		return mx
	}
	return len(s)
}
