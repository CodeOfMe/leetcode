// 1210. Minimum Moves to Reach Target with Rotations
package sol

type state struct{ i, j, hv int }

// 状态 (i, j, hv)：蛇头在 (i,j)。hv=0 水平（占 (i,j-1),(i,j)），hv=1 竖直（占 (i-1,j),(i,j)）
// BFS 逐层扩展，记录已访问状态
func minimumMoves(grid [][]int) int {
    n := len(grid)
    key := func(i, j, hv int) int { return (i*n+j)*2 + hv }
    seen := make([]bool, n*n*2)
    q := []state{{0, 1, 0}} // 初始：水平，头在 (0,1)
    seen[key(0, 1, 0)] = true
    move := 0
    for len(q) > 0 {
        nw := []state{}
        for _, st := range q {
            i, j, hv := st.i, st.j, st.hv
            // 到达终点且水平
            if i == n-1 && j == n-1 && hv == 0 {
                return move
            }
            if hv == 1 {
                // 竖直：向下平移
                if i < n-1 && grid[i+1][j] == 0 {
                    k := key(i+1, j, 1)
                    if !seen[k] {
                        seen[k] = true
                        nw = append(nw, state{i + 1, j, 1})
                    }
                }
                // 竖直：向右平移 + 旋转成水平
                if j+1 < n && grid[i][j+1] == 0 && grid[i-1][j+1] == 0 {
                    k1 := key(i, j+1, 1)
                    if !seen[k1] {
                        seen[k1] = true
                        nw = append(nw, state{i, j + 1, 1})
                    }
                    k0 := key(i-1, j+1, 0)
                    if !seen[k0] {
                        seen[k0] = true
                        nw = append(nw, state{i - 1, j + 1, 0})
                    }
                }
            } else {
                // 水平：向右平移
                if j+1 < n && grid[i][j+1] == 0 {
                    k := key(i, j+1, 0)
                    if !seen[k] {
                        seen[k] = true
                        nw = append(nw, state{i, j + 1, 0})
                    }
                }
                // 水平：向下平移 + 旋转成竖直
                if i+1 < n && grid[i+1][j] == 0 && grid[i+1][j-1] == 0 {
                    k0 := key(i+1, j, 0)
                    if !seen[k0] {
                        seen[k0] = true
                        nw = append(nw, state{i + 1, j, 0})
                    }
                    k1 := key(i+1, j-1, 1)
                    if !seen[k1] {
                        seen[k1] = true
                        nw = append(nw, state{i + 1, j - 1, 1})
                    }
                }
            }
        }
        q = nw
        move++
    }
    return -1
}
