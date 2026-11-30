// 130. Surrounded Regions
package sol

// explore 深度优先搜索，把与边界 'O' 相连的 'O' 标记为 'S'（Safe）
func explore(board [][]byte, m, n, i, j int) {
	board[i][j] = 'S'
	dx := [4]int{-1, 1, 0, 0}
	dy := [4]int{0, 0, -1, 1}
	for k := 0; k < 4; k++ {
		x, y := i+dx[k], j+dy[k]
		if 0 <= x && x < m && 0 <= y && y < n && board[x][y] == 'O' {
			explore(board, m, n, x, y)
		}
	}
}

// solve 原地修改 board：先把边界相连的 'O' 标成 'S'，剩余 'O' 变 'X'，最后 'S' 还原为 'O'
func solve(board [][]byte) {
	m := len(board)
	n := 0
	if m > 0 {
		n = len(board[0])
	}
	if m == 0 || n == 0 {
		return
	}

	// 遍历四个边界，把 'O' 及其相连的 'O' 标记为 'S'
	lim := m
	if n > lim {
		lim = n
	}
	for i := 0; i < lim; i++ {
		if i < m && board[i][0] == 'O' {
			explore(board, m, n, i, 0)
		}
		if i < m && board[i][n-1] == 'O' {
			explore(board, m, n, i, n-1)
		}
		if i < n && board[0][i] == 'O' {
			explore(board, m, n, 0, i)
		}
		if i < n && board[m-1][i] == 'O' {
			explore(board, m, n, m-1, i)
		}
	}

	// 剩余的 'O' 全部变 'X'，'S' 还原为 'O'
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if board[i][j] == 'S' {
				board[i][j] = 'O'
			} else if board[i][j] == 'O' {
				board[i][j] = 'X'
			}
		}
	}
}
