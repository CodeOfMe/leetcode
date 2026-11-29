// 150. Evaluate Reverse Polish Notation
package sol

import "strconv"

func evalRPN(tokens []string) int {
	// 使用栈来处理逆波兰表达式
	stack := []int{}

	for _, token := range tokens {
		// 如果当前 token 不是操作符，则将其转化为整数并压入栈中
		if token != "+" && token != "-" && token != "*" && token != "/" {
			v, _ := strconv.Atoi(token)
			stack = append(stack, v)
		} else {
			// 弹出两个数字进行运算
			num2 := stack[len(stack)-1]
			num1 := stack[len(stack)-2]
			stack = stack[:len(stack)-2]

			// 根据操作符执行相应的数学运算，并将结果重新压入栈中
			var last int
			switch token {
			case "+":
				last = num1 + num2
			case "-":
				last = num1 - num2
			case "*":
				last = num1 * num2
			case "/":
				// Go 整除向零截断，与 Python 的 int(num1/num2) 一致
				last = num1 / num2
			}
			stack = append(stack, last)
		}
	}
	// 最后栈中仅剩一个元素即为计算结果
	return stack[len(stack)-1]
}
