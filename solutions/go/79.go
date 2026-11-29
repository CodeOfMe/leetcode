// 79. Word Search
package sol

// 深度优先搜索：从 (i,j) 出发匹配 word[k]，visited 标记已访问坐标
func exist(board [][]byte, word string) bool {
    m := len(board)
    n := 0
    if m > 0 {
        n = len(board[0])
    }
    o := len(word)
    if o == 0 {
        return true
    }
    visited := make([][]bool, m)
    for i := range visited {
        visited[i] = make([]bool, n)
    }
    dx := [4]int{-1, 0, 1, 0}
    dy := [4]int{0, -1, 0, 1}
    var explore func(i, j, k int) bool
    explore = func(i, j, k int) bool {
        for d := 0; d < 4; d++ {
            x, y := i+dx[d], j+dy[d]
            if k >= o {
                return true
            }
            if x >= 0 && x < m && y >= 0 && y < n &&
                board[x][y] == word[k] && !visited[x][y] {
                visited[x][y] = true
                if explore(x, y, k+1) {
                    return true
                }
                visited[x][y] = false // 回溯
            }
        }
        return false
    }
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if board[i][j] == word[0] {
                visited[i][j] = true
                if explore(i, j, 1) {
                    return true
                }
                visited[i][j] = false
            }
        }
    }
    return false
}
