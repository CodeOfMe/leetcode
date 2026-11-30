// 224. Basic Calculator
package sol

// item 表示栈里的元素：操作符或数字。
type item struct {
	isOp bool
	val  int
}

// 用栈保存中间结果与操作符，忠实还原 Python 的栈式算法。
func calculate(s string) int {
	st := []item{}
	calc := func(n2, op, n1 int) int {
		if op == '+' {
			return n1 + n2
		}
		return n1 - n2
	}

	i, num := 0, 0
	n := len(s)
	for i < n {
		j := i
		// 将连续的数字转换为整数并记录位置
		for j < n && s[j] >= '0' && s[j] <= '9' {
			num = num*10 + int(s[j]-'0')
			j++
		}

		if i != j {
			// 解析了一个数字：若栈非空且前一个字符不是 '('，则合并
			if len(st) > 0 && s[i-1] != '(' {
				op := st[len(st)-1].val
				st = st[:len(st)-1] // 操作符
				n1 := st[len(st)-1].val
				st = st[:len(st)-1] // 左操作数
				st = append(st, item{false, calc(num, op, n1)})
			} else {
				st = append(st, item{false, num})
			}
			num = 0
			j = j - 1
		} else if s[i] == '+' || s[i] == '-' {
			// 遇到加减号，直接压入栈中
			st = append(st, item{true, int(s[i])})
		} else if s[i] == ')' && len(st) > 1 {
			// 遇到右括号：弹出 右操作数 / 操作符 / 左操作数 进行计算
			n2 := st[len(st)-1].val
			st = st[:len(st)-1]
			op := st[len(st)-1].val
			st = st[:len(st)-1]
			n1 := st[len(st)-1].val
			st = st[:len(st)-1]
			st = append(st, item{false, calc(n2, op, n1)})
		}

		i = j + 1
	}

	return st[len(st)-1].val // 最终结果在栈顶
}
