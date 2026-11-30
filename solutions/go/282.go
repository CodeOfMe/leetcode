// 282. Expression Add Operators
package sol

// 每个表达式串 s 唯一确定 (val,cur,coeff)，从同一前缀扩展的子串互不相同，
// 用 struct 作为 map key 忠实还原 Python 的状态集合去重。逐字符 BFS，最终取 val==target。
type state282 struct {
	s     string
	val   int64
	cur   int64
	coeff int64
}

func addOperators(num string, target int) []string {
	q := map[state282]bool{{"", 0, 0, 1}: true}
	for i := 0; i < len(num); i++ {
		c := int64(num[i] - '0')
		newQ := map[state282]bool{}
		for st := range q {
			if i > 0 { // 非首字符
				newQ[state282{st.s + "+" + string(num[i]), st.val + c, c, 1}] = true
				newQ[state282{st.s + "-" + string(num[i]), st.val - c, c, -1}] = true
				newQ[state282{st.s + "*" + string(num[i]), st.val + st.cur*st.coeff*(c-1), c, st.cur * st.coeff}] = true
			}
			// 处理前导零
			if len(st.s) > 0 && st.s[len(st.s)-1] == '0' && st.cur == 0 {
				continue
			}
			pre := st.cur
			nc := st.cur*10 + c
			newQ[state282{st.s + string(num[i]), st.val + st.coeff*(nc-pre), nc, st.coeff}] = true
		}
		q = newQ
	}
	res := []string{}
	for st := range q {
		if st.val == int64(target) {
			res = append(res, st.s)
		}
	}
	return res
}
