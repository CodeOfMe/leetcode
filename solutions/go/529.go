// 529. Minesweeper
package sol

// 忠实移植 Python 的 explore 深度优先搜索。
func updateBoard(board [][]byte, click []int) [][]byte {
	m, n := len(board), 0
	if m > 0 {
		n = len(board[0])
	}
	visited := make([][]bool, m)
	for i := range visited {
		visited[i] = make([]bool, n)
	}
	var explore func(i, j int)
	explore = func(i, j int) {
		visited[i][j] = true
		if board[i][j] == 'M' {
			board[i][j] = 'X'
			return
		}
		di := [8]int{-1, 1, 0, 0, -1, -1, 1, 1}
		dj := [8]int{0, 0, -1, 1, -1, 1, 1, -1}
		cnt := 0
		var adj [8][2]int
		adjN := 0
		for d := 0; d < 8; d++ {
			ni, nj := i+di[d], j+dj[d]
			if ni >= 0 && ni < m && nj >= 0 && nj < n {
				if board[ni][nj] == 'M' {
					cnt++
				} else if !visited[ni][nj] {
					adj[adjN] = [2]int{ni, nj}
					adjN++
				}
			}
		}
		if cnt == 0 {
			board[i][j] = 'B'
			for d := 0; d < adjN; d++ {
				explore(adj[d][0], adj[d][1])
			}
		} else {
			board[i][j] = byte('0' + cnt)
		}
	}
	explore(click[0], click[1])
	return board
}
