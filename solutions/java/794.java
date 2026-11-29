// 794. Valid Tic-Tac-Toe State
import java.util.*;
class Solution {
    // 检查给定玩家 player 是否有胜利位置（行、列、对角线）
    private boolean checkWinPositions(char[][] board, char player) {
        for (int i = 0; i < 3; i++)
            if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
                return true;
        for (int i = 0; i < 3; i++)
            if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
                return true;
        if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
            (board[0][2] == player && board[1][1] == player && board[2][0] == player))
            return true;
        return false;
    }

    // 判断井字棋棋盘是否是一个合法的对局状态
    public boolean validTicTacToe(String[] board) {
        char[][] b = new char[3][3];
        int xCount = 0, oCount = 0;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                b[i][j] = board[i].charAt(j);
                if (b[i][j] == 'X') xCount++;
                else if (b[i][j] == 'O') oCount++;
            }

        // 棋子数量必须合理：O 不多于 X，X 至多多 1
        if (oCount > xCount || xCount - oCount > 1) return false;

        // 胜利条件必须合理：不能双方都赢
        if (checkWinPositions(b, 'O')) {
            if (checkWinPositions(b, 'X')) return false;
            return oCount == xCount;
        }
        if (checkWinPositions(b, 'X') && xCount != oCount + 1) return false;
        return true;
    }
}
