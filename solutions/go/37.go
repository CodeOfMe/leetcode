// 37. Sudoku Solver
package sol

// 行、列、宫集合 + 待填位置队列，DFS 回溯求解
func solveSudoku(board [][]byte) {
	rows := make([]map[byte]bool, 9)
	cols := make([]map[byte]bool, 9)
	triples := make([]map[byte]bool, 9)
	for k := 0; k < 9; k++ {
		rows[k] = map[byte]bool{}
		cols[k] = map[byte]bool{}
		triples[k] = map[byte]bool{}
	}

	type pos struct{ r, c int }
	visit := []pos{}

	for r := 0; r < 9; r++ {
		for c := 0; c < 9; c++ {
			if board[r][c] != '.' {
				rows[r][board[r][c]] = true
				cols[c][board[r][c]] = true
				triples[(r/3)*3+(c/3)][board[r][c]] = true
			} else {
				visit = append(visit, pos{r, c})
			}
		}
	}

	var dfs func() bool
	dfs = func() bool {
		if len(visit) == 0 {
			return true
		}

		p := visit[0]
		r, c := p.r, p.c
		t := (r/3)*3 + (c/3)

		for d := byte('1'); d <= byte('9'); d++ {
			if !rows[r][d] && !cols[c][d] && !triples[t][d] {
				board[r][c] = d
				rows[r][d] = true
				cols[c][d] = true
				triples[t][d] = true

				// 移除队首位置
				visit = visit[1:]

				if dfs() {
					return true
				}

				// 回溯：把位置重新放回队首
				visit = append([]pos{p}, visit...)

				board[r][c] = '.'
				delete(rows[r], d)
				delete(cols[c], d)
				delete(triples[t], d)
			}
		}
		return false
	}

	dfs()
}
