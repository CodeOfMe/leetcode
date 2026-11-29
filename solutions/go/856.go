// 856. Score of Parentheses
package sol

// scoreOfParentheses 栈解法：遇左括号压 0，遇右括号弹栈计算子式分数
func scoreOfParentheses(s string) int {
	stack := []int{}
	res := 0
	for _, c := range s {
		if c == '(' {
			stack = append(stack, 0) // 对应其右括号的分值先设 0
		} else {
			// add = 2 * pop or 1（pop 为 0 时取 1）
			pop := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			add := 2 * pop
			if add == 0 {
				add = 1
			}
			if len(stack) > 0 {
				stack[len(stack)-1] += add
			} else {
				res += add
			}
		}
	}
	return res
}
