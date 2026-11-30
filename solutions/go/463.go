// 463. Island Perimeter
package sol

func islandPerimeter(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    used := make([][]bool, m)
    for i := range used {
        used[i] = make([]bool, n)
    }
    res := 0
    // DFS：每块陆地先加 4，遇到相邻陆地各减 1 条共享边
    var dfs func(i, j int)
    dfs = func(i, j int) {
        used[i][j] = true
        res += 4
        dx := []int{-1, 1, 0, 0}
        dy := []int{0, 0, -1, 1}
        for d := 0; d < 4; d++ {
            x, y := i+dx[d], j+dy[d]
            if x >= 0 && x < m && y >= 0 && y < n && grid[x][y] != 0 {
                res -= 1
                if !used[x][y] {
                    dfs(x, y)
                }
            }
        }
    }
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 && !used[i][j] {
                dfs(i, j)
            }
        }
    }
    return res
}
