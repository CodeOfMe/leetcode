// 289. Game of Life
package sol

func gameOfLife(board [][]int) {
    m, n := len(board), len(board[0])
    // 创建一个新的矩阵用于存储新的状态
    matrix := make([][]int, m)
    for i := range matrix {
        matrix[i] = make([]int, n)
    }
    // 8 个邻居方向
    dirs := [8][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {1, 1}, {-1, 1}, {1, -1}}

    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            cnt := 0
            // 计算当前元素周围的存活细胞数量
            for _, d := range dirs {
                x, y := i+d[0], j+d[1]
                if x >= 0 && x < m && y >= 0 && y < n && board[x][y] == 1 {
                    cnt++
                }
            }
            // 活细胞且 2<=cnt<=3 存活；死细胞且 cnt==3 复活
            if (board[i][j] == 1 && cnt >= 2 && cnt <= 3) || (board[i][j] == 0 && cnt == 3) {
                matrix[i][j] = 1
            }
        }
    }
    // 将原矩阵的状态更新为新的状态
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            board[i][j] = matrix[i][j]
        }
    }
}
