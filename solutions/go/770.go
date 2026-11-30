// 770. Basic Calculator IV
package sol

import (
    "sort"
    "strconv"
    "strings"
)

// 项 term: 变量名列表(升序) + 系数。多项式是有序项切片(长度降序、同长字典序升序)。
type term struct {
    v []string
    c int
}

type calc770 struct {
    d   map[string]int
    ts  []string
    idx int
}

func before770(a, b []string) bool {
    if len(a) > len(b) {
        return true
    }
    if len(a) < len(b) {
        return false
    }
    return strings.Join(a, "\x00") < strings.Join(b, "\x00")
}

func (s *calc770) add(p, q []term) []term {
    r := []term{}
    i, j := 0, 0
    for i < len(p) && j < len(q) {
        if strings.Join(p[i].v, "\x00") == strings.Join(q[j].v, "\x00") {
            if p[i].c+q[j].c != 0 {
                r = append(r, term{p[i].v, p[i].c + q[j].c})
            }
            i++
            j++
        } else if before770(p[i].v, q[j].v) {
            r = append(r, p[i])
            i++
        } else {
            r = append(r, q[j])
            j++
        }
    }
    r = append(r, p[i:]...)
    r = append(r, q[j:]...)
    return r
}

func (s *calc770) neg(p []term) []term {
    r := []term{}
    for _, t := range p {
        r = append(r, term{t.v, -t.c})
    }
    return r
}

func (s *calc770) sub(p, q []term) []term { return s.add(p, s.neg(q)) }

func (s *calc770) mult(p, q []term) []term {
    r := []term{}
    for _, t := range p {
        for _, u := range q {
            v := append([]string{}, t.v...)
            v = append(v, u.v...)
            sort.Strings(v)
            r = s.add(r, []term{{v, t.c * u.c}})
        }
    }
    return r
}

func (s *calc770) prec(c string) int {
    if c == ")" {
        return 0
    }
    if c == "+" || c == "-" {
        return 1
    }
    return 2
}

func isnum(t string) bool { return len(t) > 0 && t[0] >= '0' && t[0] <= '9' }

func (s *calc770) expr(p int) []term {
    var v []term
    t0 := s.ts[s.idx]
    if t0 == "(" {
        s.idx++
        v = s.expr(0)
        s.idx++
    } else if t0 == "-" {
        s.idx++
        v = s.neg(s.expr(3))
    } else if isnum(t0) {
        val, _ := strconv.Atoi(t0)
        if val != 0 {
            v = []term{{[]string{}, val}}
        }
    } else {
        val, ok := s.d[t0]
        if ok {
            if val != 0 {
                v = []term{{[]string{}, val}}
            }
        } else {
            v = []term{{[]string{t0}, 1}}
        }
    }
    for s.idx < len(s.ts)-2 && s.prec(s.ts[s.idx+1]) > p {
        op := s.ts[s.idx+1]
        s.idx += 2
        v2 := s.expr(s.prec(op))
        if op == "+" {
            v = s.add(v, v2)
        } else if op == "-" {
            v = s.sub(v, v2)
        } else if op == "*" {
            v = s.mult(v, v2)
        }
    }
    return v
}

func basicCalculatorIV(s string, evalvars []string, evalints []int) []string {
    s = strings.ReplaceAll(s, " ", "")
    st := &calc770{d: map[string]int{}}
    for i := range evalvars {
        st.d[evalvars[i]] = evalints[i]
    }
    // 模拟 re.findall(r'\d+|[-()+*]|[^-()+*]+')
    for i := 0; i < len(s); {
        c := s[i]
        if c >= '0' && c <= '9' {
            a := i
            for i < len(s) && s[i] >= '0' && s[i] <= '9' {
                i++
            }
            st.ts = append(st.ts, s[a:i])
        } else if c == '-' || c == '(' || c == ')' || c == '+' || c == '*' {
            st.ts = append(st.ts, string(c))
            i++
        } else {
            a := i
            for i < len(s) && !(s[i] >= '0' && s[i] <= '9') &&
                s[i] != '-' && s[i] != '(' && s[i] != ')' && s[i] != '+' && s[i] != '*' {
                i++
            }
            st.ts = append(st.ts, s[a:i])
        }
    }
    res := st.expr(3)
    var full strings.Builder
    for _, t := range res {
        rev := []string{}
        for k := len(t.v) - 1; k >= 0; k-- {
            rev = append(rev, t.v[k])
        }
        name := strings.Join(rev, "*")
        full.WriteString(strconv.Itoa(t.c) + " * " + name)
    }
    trimmed := strings.Trim(full.String(), "+ ")
    return []string{trimmed}
}
