// 1020. Number of Enclaves
package sol

// numEnclaves 先把与边界连通的陆地方块用 DFS 全部置 0，再统计剩余 1 的个数。
func numEnclaves(A [][]int) int {
    m, n := len(A), len(A[0])
    var dfs func(i, j int)
    dfs = func(i, j int) {
        A[i][j] = 0
        dirs := [4][2]int{{i - 1, j}, {i + 1, j}, {i, j - 1}, {i, j + 1}}
        for _, d := range dirs {
            x, y := d[0], d[1]
            if x >= 0 && x < m && y >= 0 && y < n && A[x][y] == 1 {
                dfs(x, y)
            }
        }
    }
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if A[i][j] == 1 && (i == 0 || j == 0 || i == m-1 || j == n-1) {
                dfs(i, j)
            }
        }
    }
    sum := 0
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            sum += A[i][j]
        }
    }
    return sum
}
