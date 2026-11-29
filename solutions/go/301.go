// 301. Remove Invalid Parentheses
package sol

// 与 Python 一致：用集合逐字符扩展并去重状态。
// 状态 (构造串 st, 待删左 l, 待删右 r, 当前左括号数 lCur, 当前右括号 rCur)。
// 同层中计数完全由 st 决定，故按字符串去重等价于按元组去重。

type state301 struct {
	st           string
	l, r, lCur, rCur int
}

func removeInvalidParentheses(s string) []string {
	l, r := 0, 0
	for _, c := range s {
		if c != '(' && c != ')' {
			continue
		}
		if c == '(' {
			l++
		} else if l > 0 {
			l--
		} else {
			r++
		}
	}
	q := []state301{{"", l, r, 0, 0}}
	for _, c := range s {
		seen := map[string]bool{}
		var nxt []state301
		add := func(st string, l, r, lCur, rCur int) {
			if !seen[st] {
				seen[st] = true
				nxt = append(nxt, state301{st, l, r, lCur, rCur})
			}
		}
		for _, cur := range q {
			switch c {
			case '(':
				add(cur.st+"(", cur.l, cur.r, cur.lCur+1, cur.rCur)
				if cur.l > 0 {
					add(cur.st, cur.l-1, cur.r, cur.lCur, cur.rCur)
				}
			case ')':
				if cur.lCur > 0 {
					add(cur.st+")", cur.l, cur.r, cur.lCur-1, cur.rCur)
				} else {
					add(cur.st+")", cur.l, cur.r, cur.lCur, cur.rCur+1)
				}
				if cur.r > 0 {
					add(cur.st, cur.l, cur.r-1, cur.lCur, cur.rCur)
				}
			default:
				add(cur.st+string(c), cur.l, cur.r, cur.lCur, cur.rCur)
			}
		}
		q = nxt
	}
	ansSet := map[string]bool{}
	var ans []string
	for _, st := range q {
		if st.l == 0 && st.r == 0 && st.lCur == 0 && st.rCur == 0 && !ansSet[st.st] {
			ansSet[st.st] = true
			ans = append(ans, st.st)
		}
	}
	return ans
}
