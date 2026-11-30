// 934. Shortest Bridge
package sol

// 先把第一个岛屿 DFS 染成 -1 并入队，再 BFS 向外扩散直到碰到第二个岛屿。
func shortestBridge(grid [][]int) int {
    n := len(grid)
    var q [][2]int
    var dfs func(i, j int)
    dx := []int{-1, 1, 0, 0}
    dy := []int{0, 0, -1, 1}
    dfs = func(i, j int) {
        grid[i][j] = -1
        q = append(q, [2]int{i, j})
        for k := 0; k < 4; k++ {
            x, y := i+dx[k], j+dy[k]
            if x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 1 {
                dfs(x, y)
            }
        }
    }
    found := false
    for i := 0; i < n && !found; i++ {
        for j := 0; j < n && !found; j++ {
            if grid[i][j] != 0 { dfs(i, j); found = true }
        }
    }
    step := 0
    for {
        nw := [][2]int{}
        for _, c := range q {
            i, j := c[0], c[1]
            for k := 0; k < 4; k++ {
                x, y := i+dx[k], j+dy[k]
                if x >= 0 && x < n && y >= 0 && y < n {
                    if grid[x][y] == 1 {
                        return step
                    } else if grid[x][y] == 0 {
                        grid[x][y] = -1
                        nw = append(nw, [2]int{x, y})
                    }
                }
            }
        }
        step++
        q = nw
    }
}
