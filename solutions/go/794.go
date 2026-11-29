// 794. Valid Tic-Tac-Toe State
package sol

// 检查给定玩家 player 是否有胜利位置（行、列、对角线）
func checkWinPositions(board []string, player byte) bool {
	for i := 0; i < 3; i++ {
		if board[i][0] == player && board[i][1] == player && board[i][2] == player {
			return true
		}
	}
	for i := 0; i < 3; i++ {
		if board[0][i] == player && board[1][i] == player && board[2][i] == player {
			return true
		}
	}
	if (board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
		(board[0][2] == player && board[1][1] == player && board[2][0] == player) {
		return true
	}
	return false
}

// 判断井字棋棋盘是否是一个合法的对局状态
func validTicTacToe(board []string) bool {
	var xCount, oCount int
	for i := 0; i < 3; i++ {
		for j := 0; j < 3; j++ {
			if board[i][j] == 'X' {
				xCount++
			} else if board[i][j] == 'O' {
				oCount++
			}
		}
	}

	// 棋子数量必须合理：O 不多于 X，X 至多多 1
	if oCount > xCount || xCount-oCount > 1 {
		return false
	}

	// 胜利条件必须合理：不能双方都赢
	if checkWinPositions(board, 'O') {
		if checkWinPositions(board, 'X') {
			return false
		}
		return oCount == xCount
	}
	if checkWinPositions(board, 'X') && xCount != oCount+1 {
		return false
	}
	return true
}
