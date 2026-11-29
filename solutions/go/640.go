// 640. Solve the Equation
package sol

import "strconv"

// calc 计算表达式 eq 中 x 的系数与常数项
func calc(eq string) (int, int) {
	smX, smNum := 0, 0
	add := true                 // 当前项符号
	num, hasNum := 0, false     // 当前累积数字
	for _, ch := range eq {
		if ch >= '0' && ch <= '9' {
			num = num*10 + int(ch-'0')
			hasNum = true
		} else if ch == 'x' {
			if hasNum {
				if add {
					smX += num
				} else {
					smX -= num
				}
			} else if add {
				smX++
			} else {
				smX--
			}
			num, hasNum = 0, false
		} else { // '+' 或 '-'
			if hasNum {
				if add {
					smNum += num
				} else {
					smNum -= num
				}
			}
			num, hasNum = 0, false
			add = ch == '+'
		}
	}
	return smX, smNum
}

// solveEquation 求解一元一次方程
func solveEquation(equation string) string {
	pos := -1
	for i := 0; i < len(equation); i++ {
		if equation[i] == '=' {
			pos = i
			break
		}
	}
	lX, lNum := calc(equation[:pos])
	rX, rNum := calc(equation[pos+1:])

	if lX == rX {
		if lNum != rNum {
			return "No solution"
		}
		return "Infinite solutions"
	}
	// 方程保证整除，整除截断与 Python floor 结果一致
	return "x=" + strconv.Itoa((lNum-rNum)/(rX-lX))
}
