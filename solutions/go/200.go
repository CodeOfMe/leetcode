// 200. Number of Islands
package sol

// 计算给定二维网格中岛屿的数量
func numIslands(grid [][]byte) int {
    if len(grid) == 0 {
        return 0
    }
    n, m := len(grid), len(grid[0])
    res := 0

    // 使用深度优先搜索探索岛屿：把访问过的 '1' 标记为 'x'
    var explore func(i, j int)
    explore = func(i, j int) {
        grid[i][j] = 'x'
        if i > 0 && grid[i-1][j] == '1' {
            explore(i-1, j)
        }
        if j > 0 && grid[i][j-1] == '1' {
            explore(i, j-1)
        }
        if i+1 < n && grid[i+1][j] == '1' {
            explore(i+1, j)
        }
        if j+1 < m && grid[i][j+1] == '1' {
            explore(i, j+1)
        }
    }

    for i := 0; i < n; i++ {
        for j := 0; j < m; j++ {
            if grid[i][j] == '1' {
                explore(i, j)
                res += 1
            }
        }
    }
    return res
}
