// 20. Valid Parentheses
package sol

import "strings"

// 用栈：左括号入栈，右括号检查栈顶是否匹配（忠实还原 Python）
func isValid(s string) bool {
    lefts := "([{"
    rights := ")]}"
    stack := []byte{}
    for i := 0; i < len(s); i++ {
        c := s[i]
        li := strings.IndexByte(lefts, c)
        if li >= 0 {
            stack = append(stack, c)
            continue
        }
        ri := strings.IndexByte(rights, c)
        if len(stack) == 0 {
            return false
        }
        popped := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if strings.IndexByte(lefts, popped) != ri {
            return false
        }
    }
    return len(stack) == 0
}
