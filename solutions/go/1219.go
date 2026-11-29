// 1219. Path with Maximum Gold
package sol

// getMaximumGold 从每个有黄金的格子出发做 dfs，求最多能采集的黄金
func getMaximumGold(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    dp := make([][]int, m)
    seen := make([][]int, m)
    for i := range dp {
        dp[i] = make([]int, n)
        seen[i] = make([]int, n)
    }

    var dfs func(i, j, value int)
    dfs = func(i, j, value int) {
        seen[i][j] = 1 // 标记当前位置已访问
        if value > dp[i][j] {
            dp[i][j] = value // 更新当前位置的最大值
        }
        dx := []int{-1, 1, 0, 0}
        dy := []int{0, 0, -1, 1}
        for t := 0; t < 4; t++ {
            x, y := i+dx[t], j+dy[t]
            if x >= 0 && x < m && y >= 0 && y < n && grid[x][y] > 0 && seen[x][y] == 0 {
                dfs(x, y, value+grid[x][y])
            }
        }
        seen[i][j] = 0 // 回溯：移除当前节点
    }

    // 遍历整个网格，寻找起点并进行深度优先搜索
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] != 0 {
                dfs(i, j, grid[i][j])
            }
        }
    }

    res := 0
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if dp[i][j] > res {
                res = dp[i][j]
            }
        }
    }
    return res
}
