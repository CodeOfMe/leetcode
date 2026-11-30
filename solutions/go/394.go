// 394. Decode String
package sol

type frame struct {
	str string
	num int
}

// decodeString 解码字符串的实现。使用栈来帮助处理嵌套的括号结构。
func decodeString(s string) string {
	stack := []frame{}
	num := 0
	str := ""
	for _, c := range s {
		switch {
		// 遇到左括号时，将当前累积的数和字符串压入栈中，并重置它们
		case c == '[':
			stack = append(stack, frame{str: str, num: num})
			num = 0
			str = ""
		// 遇到右括号时，从栈中弹出上一个数和字符串，并更新当前的解码结果
		case c == ']':
			top := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			cur := str
			str = top.str
			for r := 0; r < top.num; r++ {
				str += cur
			}
		// 当前字符是数字时，构建数字
		case c >= '0' && c <= '9':
			num = num*10 + int(c-'0')
		// 其他情况下直接拼接当前字符
		default:
			str += string(c)
		}
	}
	return str
}
