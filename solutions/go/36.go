// 36. Valid Sudoku
package sol

// 用行、列、宫三组集合记录数字出现情况，重复即无效
func isValidSudoku(board [][]byte) bool {
	rows := map[int]map[byte]bool{}
	cols := map[int]map[byte]bool{}
	triples := map[[2]int]map[byte]bool{}

	for i := 0; i < 9; i++ {
		for j := 0; j < 9; j++ {
			c := board[i][j]
			if c != '.' {
				t := [2]int{i / 3, j / 3}
				if rows[i][c] || cols[j][c] || triples[t][c] {
					return false
				}
				if rows[i] == nil {
					rows[i] = map[byte]bool{}
				}
				if cols[j] == nil {
					cols[j] = map[byte]bool{}
				}
				if triples[t] == nil {
					triples[t] = map[byte]bool{}
				}
				rows[i][c] = true
				cols[j][c] = true
				triples[t][c] = true
			}
		}
	}
	return true
}
