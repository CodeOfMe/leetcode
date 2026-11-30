// 773. Sliding Puzzle
package sol

func slidingPuzzle(board [][]int) int {
    moves := [][]int{{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}}
    b := []byte{}
    for _, row := range board {
        for _, c := range row {
            b = append(b, byte('0'+c))
        }
    }
    s := string(b)
    zero := 0
    for i := 0; i < len(s); i++ {
        if s[i] == '0' {
            zero = i
        }
    }
    used := map[string]bool{}
    type node struct {
        s string
        i int
    }
    q := []node{{s, zero}}
    cnt := 0
    for len(q) > 0 {
        var nw []node
        for _, nd := range q {
            cur := []byte(nd.s)
            used[nd.s] = true
            if nd.s == "123450" {
                return cnt
            }
            for _, mv := range moves[nd.i] {
                ns := make([]byte, len(cur))
                copy(ns, cur)
                ns[nd.i], ns[mv] = ns[mv], ns[nd.i]
                key := string(ns)
                if !used[key] {
                    nw = append(nw, node{key, mv})
                }
            }
        }
        cnt++
        q = nw
    }
    return -1
}
