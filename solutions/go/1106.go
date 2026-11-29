// 1106. Parsing A Boolean Expression
package sol

// parseBoolExpr 用栈解析布尔表达式，栈元素为 bool 或运算符 rune。
func parseBoolExpr(expression string) bool {
    var stack []any

    for _, c := range expression {
        if c == ')' {
            // 弹出括号内的操作数，直到遇到左括号
            var cache []bool
            for stack[len(stack)-1] != '(' {
                top := stack[len(stack)-1]
                stack = stack[:len(stack)-1]
                cache = append(cache, top.(bool))
            }
            stack = stack[:len(stack)-1] // 弹出 '('
            cur := stack[len(stack)-1]   // 运算符
            stack = stack[:len(stack)-1]

            switch cur {
            case '&':
                all := true
                for _, b := range cache {
                    if !b {
                        all = false
                        break
                    }
                }
                stack = append(stack, all)
            case '|':
                anyv := false
                for _, b := range cache {
                    if b {
                        anyv = true
                        break
                    }
                }
                stack = append(stack, anyv)
            default: // '!'
                last := cache[len(cache)-1]
                stack = append(stack, !last)
            }
        } else if c != ',' {
            // 't'/'f' 转布尔，其余（'&','|','!','('）作为运算符入栈
            switch c {
            case 't':
                stack = append(stack, true)
            case 'f':
                stack = append(stack, false)
            default:
                stack = append(stack, c)
            }
        }
    }
    return stack[len(stack)-1].(bool)
}
