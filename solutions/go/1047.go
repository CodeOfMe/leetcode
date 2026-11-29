// 1047. Remove All Adjacent Duplicates In String
package sol

// removeDuplicates 用栈去除相邻重复字符
func removeDuplicates(S string) string {
	stack := []byte{}
	for i := 0; i < len(S); i++ {
		c := S[i]
		if len(stack) > 0 && stack[len(stack)-1] == c {
			stack = stack[:len(stack)-1]
		} else {
			stack = append(stack, c)
		}
	}
	return string(stack)
}
