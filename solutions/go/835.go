// 835. Image Overlap
package sol

func largestOverlap(a [][]int, b [][]int) int {
    n := len(a)
    best := 0
    // 枚举所有平移量 (-n+1 .. n-1)
    for v := -n + 1; v <= n-1; v++ {
        for h := -n + 1; h <= n-1; h++ {
            ov := 0
            for i := 0; i < n; i++ {
                for j := 0; j < n; j++ {
                    r, c := i+v, j+h
                    if r >= 0 && r < n && c >= 0 && c < n {
                        if a[i][j] == 1 && b[r][c] == 1 {
                            ov++
                        }
                    }
                }
            }
            if ov > best {
                best = ov
            }
        }
    }
    return best
}
