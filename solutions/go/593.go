// 593. Valid Square
package sol

// validSquare 判断四点能否构成非退化正方形：点对距离去重后恰为 2 种且无 0
func validSquare(p1 []int, p2 []int, p3 []int, p4 []int) bool {
    dist2 := func(a, b []int) int {
        dx := a[0] - b[0]
        dy := a[1] - b[1]
        return dx*dx + dy*dy
    }
    pts := [][]int{p1, p2, p3, p4}
    seen := map[int]bool{}
    for i := 0; i < 4; i++ {
        for j := i + 1; j < 4; j++ {
            seen[dist2(pts[i], pts[j])] = true
        }
    }
    if len(seen) != 2 {
        return false
    }
    _, hasZero := seen[0]
    return !hasZero
}
