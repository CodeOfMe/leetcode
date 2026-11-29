// 1190. Reverse Substrings Between Each Pair of Parentheses
package sol

// 用栈保存每层字符串片段；遇 ')' 弹出当前层翻转后拼回上一层
func reverseParentheses(s string) string {
    stack := []string{""} // 初始化栈，存当前层片段
    for _, c := range s {
        if c == '(' {
            stack = append(stack, "") // 新的空层
        } else if c == ')' {
            add := reverseStr(stack[len(stack)-1]) // 翻转栈顶
            stack = stack[:len(stack)-1]
            stack[len(stack)-1] += add // 拼回上一层
        } else {
            stack[len(stack)-1] += string(c) // 普通字符追加到当前层
        }
    }
    return stack[len(stack)-1]
}

func reverseStr(s string) string {
    r := []rune(s)
    for i, j := 0, len(r)-1; i < j; i, j = i+1, j-1 {
        r[i], r[j] = r[j], r[i]
    }
    return string(r)
}
