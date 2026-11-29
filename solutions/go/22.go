// 22. Generate Parentheses
package sol

type state struct {
    l, r int
    s    string
}

// 逐层展开：每步能加左括号(l+1<=n)或右括号(l>r)。忠实还原 Python 的 BFS。
func generateParenthesis(n int) []string {
    bfs := []state{{0, 0, ""}}
    for c := 0; c < 2*n; c++ {
        var nxt []state
        for _, st := range bfs {
            if st.l+1 <= n {
                nxt = append(nxt, state{st.l + 1, st.r, st.s + "("})
            }
            if st.l-st.r != 0 {
                nxt = append(nxt, state{st.l, st.r + 1, st.s + ")"})
            }
        }
        bfs = nxt
    }
    res := []string{}
    for _, st := range bfs {
        res = append(res, st.s)
    }
    return res
}
