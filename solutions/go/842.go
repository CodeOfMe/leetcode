// 842. Split Array into Fibonacci Sequence
package sol

import "strconv"

type starter struct{ a, b, pos int }

func splitIntoFibonacci(S string) []int {
    mx := 1<<31 - 1 // 2**31 - 1
    n := len(S)
    // getStarter: 枚举前两个数 s1=S[:i], s2=S[i:j]
    arr := []starter{}
    for i := 1; i <= n-2; i++ {
        for j := i + 1; j <= n-1; j++ {
            s1, s2 := S[:i], S[i:j]
            if (s1[0] == '0' && len(s1) > 1) || (s2[0] == '0' && len(s2) > 1) {
                continue
            }
            v1, _ := strconv.Atoi(s1)
            v2, _ := strconv.Atoi(s2)
            arr = append(arr, starter{v1, v2, j})
        }
    }
    var res []int
    var dfs func(seq []int, i int) bool
    dfs = func(seq []int, i int) bool {
        if i == n { // 整个串被完整匹配
            res = append([]int{}, seq...)
            return true
        }
        sm := seq[len(seq)-2] + seq[len(seq)-1]
        l := len(strconv.Itoa(sm))
        if i+l > n {
            return false
        }
        nw, _ := strconv.Atoi(S[i : i+l])
        // 新数须等于前两数之和、且不超过 mx
        if nw == sm && sm >= 0 && sm < mx {
            if dfs(append(seq, nw), i+l) {
                return true
            }
        }
        return false
    }
    for _, p := range arr {
        seq := []int{p.a, p.b}
        if dfs(seq, p.pos) {
            return res
        }
    }
    return []int{}
}
