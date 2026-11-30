// 943. Find the Shortest Superstring
package sol

// 最大前缀重叠：b 的前缀落在 a 的后缀上
func overlap943(a, b string) int {
    for i := len(b); i > 0; i-- {
        if len(a) >= i && a[len(a)-i:] == b[:i] {
            return i
        }
    }
    return 0
}

type sol943 struct {
    U        []string
    ov       [][]int
    succMask []int
    res      string
}

func (s *sol943) dfs(i int, sup string, st int) {
    n := len(s.U)
    tail := ""
    for j := 0; j < n; j++ {
        if st&(1<<j) != 0 {
            tail += s.U[j]
        }
    }
    if len(sup+tail) < len(s.res) {
        s.res = sup + tail
    }
    if st == 0 {
        return
    }
    hasFollow := false
    if i >= 0 {
        for j := 0; j < n; j++ {
            if st&(1<<j) != 0 && s.succMask[i]&(1<<j) != 0 {
                hasFollow = true
                break
            }
        }
    }
    if i >= 0 && hasFollow {
        for j := 0; j < n; j++ {
            if st&(1<<j) != 0 && s.succMask[i]&(1<<j) != 0 {
                s.dfs(j, sup+s.U[j][s.ov[i][j]:], st&^(1<<j))
            }
        }
    } else {
        for nex := 0; nex < n; nex++ {
            if st&(1<<nex) != 0 {
                for j := 0; j < n; j++ {
                    if st&(1<<j) != 0 && j != nex && s.succMask[nex]&(1<<j) != 0 {
                        s.dfs(j, sup+s.U[nex]+s.U[j][s.ov[nex][j]:], st&^((1<<nex)|(1<<j)))
                    }
                }
            }
        }
    }
}

func shortestSuperstring(A []string) string {
    s := &sol943{}
    // 去重，等价 set(A)
    for _, x := range A {
        found := false
        for _, t := range s.U {
            if t == x { found = true; break }
        }
        if !found { s.U = append(s.U, x) }
    }
    n := len(s.U)
    s.ov = make([][]int, n)
    s.succMask = make([]int, n)
    for i := 0; i < n; i++ {
        s.ov[i] = make([]int, n)
        best := -1
        for j := 0; j < n; j++ {
            if i != j {
                s.ov[i][j] = overlap943(s.U[i], s.U[j])
                if s.ov[i][j] > best {
                    best = s.ov[i][j]
                    s.succMask[i] = 1 << j
                } else if s.ov[i][j] == best {
                    s.succMask[i] |= 1 << j
                }
            }
        }
    }
    for _, x := range A { s.res += x }
    full := 1<<n - 1
    for i := 0; i < n; i++ {
        s.dfs(i, s.U[i], full&^(1<<i))
    }
    return s.res
}
