// 419. Battleships in a Board
package sol

// 统计海图上战舰数量：每艘战舰的左上角（其上方和左方都不是 'X'）计一次。
func countBattleships(board [][]byte) int {
	cnt := 0
	for i := range board {
		for j := range board[i] {
			// 当前位置是 'X'，且上方和左方都不是 'X'，则是一艘新战舰的起点
			if board[i][j] == 'X' &&
				(i == 0 || board[i-1][j] == '.') &&
				(j == 0 || board[i][j-1] == '.') {
				cnt++
			}
		}
	}
	return cnt
}
