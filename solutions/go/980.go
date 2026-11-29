// 980. Unique Paths III
package sol

func uniquePathsIII(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    obstacles := 0
    for _, row := range grid {
        for _, c := range row {
            if c == -1 {
                obstacles++
            }
        }
    }
    visit := m*n - obstacles // 需要访问的非障碍格子数量
    walks := 0

    dx := []int{-1, 1, 0, 0}
    dy := []int{0, 0, -1, 1}

    // 深度优先搜索，参数为当前坐标 (i, j) 和已访问过的非障碍格子数量 visited
    var dfs func(i, j, visited int)
    dfs = func(i, j, visited int) {
        if grid[i][j] == 2 {
            // 到达终点，检查是否所有非障碍格子都被访问过
            if visited == visit {
                walks++
            }
            return
        }
        for d := 0; d < 4; d++ {
            x, y := i+dx[d], j+dy[d]
            // 检查边界和障碍物
            if x >= 0 && x < m && y >= 0 && y < n && grid[x][y] != -1 {
                grid[i][j]-- // 标记当前位置为已访问，防止重复访问
                dfs(x, y, visited+1)
                grid[i][j]++ // 还原现场
            }
        }
    }

    // 遍历整个网格，寻找起点并进行深度优先搜索
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 {
                grid[i][j]-- // 标记起点为已访问
                dfs(i, j, 1)
            }
        }
    }
    return walks
}
