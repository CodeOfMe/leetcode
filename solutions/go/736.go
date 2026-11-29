// 736. Parse Lisp Expression
package sol

import (
	"strconv"
	"strings"
)

func isInt(s string) bool {
	t := strings.TrimLeft(s, "-")
	if t == "" {
		return false
	}
	for i := 0; i < len(t); i++ {
		if t[i] < '0' || t[i] > '9' {
			return false
		}
	}
	return true
}

func evaluate(expression string) int {
	// 初始化作用域和表达式项列表，根节点默认为"root"
	scopes := []map[string]string{{}}
	items := [][]string{{"root"}}

	tokens := strings.Fields(strings.ReplaceAll(expression, ")", " )"))
	for _, item := range tokens {
		if len(item) > 0 && item[0] == '(' {
			// 遇到新的表达式块，添加新项并判断当前操作类型
			head := item[1:]
			items = append(items, []string{head})
			if head == "let" {
				scopes = append(scopes, copyMap(scopes[len(scopes)-1]))
			}
			continue
		} else if item == ")" {
			// 结束一个表达式块，根据块的类型进行计算或返回结果，并更新作用域和项列表
			last := items[len(items)-1]
			switch last[0] {
			case "add":
				a, _ := strconv.Atoi(last[1])
				b, _ := strconv.Atoi(last[len(last)-1])
				item = strconv.Itoa(a + b)
			case "mult":
				a, _ := strconv.Atoi(last[1])
				b, _ := strconv.Atoi(last[len(last)-1])
				item = strconv.Itoa(a * b)
			default:
				item = last[len(last)-1]
				if v, ok := scopes[len(scopes)-1][item]; ok {
					item = v
				}
				scopes = scopes[:len(scopes)-1]
			}
			items = items[:len(items)-1]
		}

		// 判断当前项是否已在作用域中，并根据情况进行值替换或更新
		top := items[len(items)-1]
		if v, ok := scopes[len(scopes)-1][item]; ok && (top[0] != "let" || len(top)%2 == 0) {
			item = v
		}

		// 处理"let"表达式，记录变量名和对应值
		if top[0] == "let" && isInt(item) {
			scopes[len(scopes)-1][top[len(top)-1]] = item
		}

		// 将当前项添加到当前操作的末尾
		items[len(items)-1] = append(items[len(items)-1], item)
	}

	// 返回最终结果
	res, _ := strconv.Atoi(items[len(items)-1][len(items[len(items)-1])-1])
	return res
}

func copyMap(m map[string]string) map[string]string {
	c := make(map[string]string, len(m))
	for k, v := range m {
		c[k] = v
	}
	return c
}
