// 1007. Minimum Domino Rotations For Equal Row
package sol

// 候选值只可能是 a[0] 或 b[0]。对候选 c：若每列满足 a[i]==c 或 b[i]==c，
// 最小转动次数为 n - max(a 中 c 的个数, b 中 c 的个数)。取两候选最小，无解 -1。
func minDominoRotations(a []int, b []int) int {
    n := len(a)
    best := n + 1
    for _, c := range [2]int{a[0], b[0]} {
        countA, countB := 0, 0
        ok := true
        for i := 0; i < n; i++ {
            if a[i] != c && b[i] != c {
                ok = false
                break
            }
            if a[i] == c {
                countA++
            }
            if b[i] == c {
                countB++
            }
        }
        if ok {
            cost := n - countA
            if countB > countA {
                cost = n - countB
            }
            if cost < best {
                best = cost
            }
        }
    }
    if best <= n {
        return best
    }
    return -1
}
