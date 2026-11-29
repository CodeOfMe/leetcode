// 726. Number of Atoms
package sol

import (
	"sort"
	"strconv"
)

func reverseStr(s string) string {
	b := []byte(s)
	for i, j := 0, len(b)-1; i < j; i, j = i+1, j-1 {
		b[i], b[j] = b[j], b[i]
	}
	return string(b)
}

func countOfAtoms(formula string) string {
	// 使用map来存储元素及其个数，从字符串末尾向前解析
	dic := map[string]int{}
	coeff, stack := 1, []int{}
	elem := ""
	cnt, i := 0, 0

	for idx := len(formula) - 1; idx >= 0; idx-- {
		c := formula[idx]
		switch {
		case c >= '0' && c <= '9':
			// 如果是数字，则计算当前数字并加到计数中
			d := int(c - '0')
			p := 1
			for p2 := 0; p2 < i; p2++ {
				p *= 10
			}
			cnt += d * p
			i++
		case c == ')':
			// 如果是右括号，将系数压入栈，并更新当前系数
			stack = append(stack, cnt)
			coeff *= cnt
			i, cnt = 0, 0
		case c == '(':
			// 如果是左括号，弹出栈顶元素作为当前系数的除数
			coeff /= stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			i, cnt = 0, 0
		case c >= 'A' && c <= 'Z':
			// 如果是大写字母，则初始化或更新元素名称，并将之前累积的元素个数存储到字典中
			elem += string(c)
			name := reverseStr(elem)
			c2 := cnt
			if c2 == 0 {
				c2 = 1
			}
			dic[name] += c2 * coeff
			elem = ""
			i, cnt = 0, 0
		case c >= 'a' && c <= 'z':
			// 如果是小写字母，则继续构建当前元素名称
			elem += string(c)
		}
	}

	// 将字典中的元素及其个数按照字母顺序输出，处理单个元素的情况
	keys := []string{}
	for k := range dic {
		keys = append(keys, k)
	}
	sort.Strings(keys)

	out := ""
	for _, k := range keys {
		v := dic[k]
		if v > 1 {
			out += k + strconv.Itoa(v)
		} else {
			out += k
		}
	}
	return out
}
