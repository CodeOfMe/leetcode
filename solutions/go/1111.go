// 1111. Maximum Nesting Depth of Two Valid Parentheses Strings
package sol

// maxDepthAfterSplit 用带符号索引的栈配对括号，交替把成对括号分到深度 1。
func maxDepthAfterSplit(seq string) []int {
    stack := []int{} // 栈中存左括号索引，正负号表示该层是否已分配
    res := make([]int, len(seq))

    for i, c := range []rune(seq) {
        if c == '(' {
            // 栈空或栈顶是负索引（该深度已分给 1）则压正索引，否则压负索引
            if len(stack) == 0 || stack[len(stack)-1] < 0 {
                stack = append(stack, i)
            } else {
                stack = append(stack, -i)
            }
        } else {
            // 遇到右括号，弹出对应的左括号索引
            ind := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            if ind >= 0 {
                // 索引为正表示之前那层分给 0，本对括号划到深度 1
                res[i] = 1
                res[ind] = 1
            }
        }
    }
    return res
}
