// 821. Shortest Distance to a Character
package sol

// 两次扫描：正向记录到左侧最近 C 的距离，反向记录到右侧最近 C 的距离，取较小者。
func shortestToChar(S string, C byte) []int {
    n := len(S)
    res := make([]int, n)
    prev := -n - 1
    for i := 0; i < n; i++ {
        if S[i] == C {
            prev = i
        }
        res[i] = i - prev
    }
    prev = 2*n + 1
    for i := n - 1; i >= 0; i-- {
        if S[i] == C {
            prev = i
        }
        if prev-i < res[i] {
            res[i] = prev - i
        }
    }
    return res
}
