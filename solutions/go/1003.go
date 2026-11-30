// 1003. Check If Word Is Valid After Substitutions
package sol

func isValid(S string) bool {
	// 栈模拟：判断字符串 S 是否由合法的 "abc" 子串组成
	stack := []byte{}
	for i := 0; i < len(S); i++ {
		ch := S[i]
		if ch == 'c' {
			// 检查栈顶两个元素是否为 'a' 和 'b'
			if len(stack) < 2 || stack[len(stack)-2] != 'a' || stack[len(stack)-1] != 'b' {
				return false
			}
			stack = stack[:len(stack)-2] // 弹出栈顶的 'b' 和 'a'
		} else {
			stack = append(stack, ch) // 其他字符直接入栈
		}
	}
	return len(stack) == 0 // 栈为空则表示所有合法子串匹配成功
}
