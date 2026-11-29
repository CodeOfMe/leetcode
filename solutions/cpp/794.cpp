// 794. Valid Tic-Tac-Toe State
#include "common.h"
class Solution {
public:
    // 检查给定玩家 player 是否有胜利位置（行、列、对角线）
    bool check_win_positions(vector<string>& board, char player) {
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
    bool validTicTacToe(vector<string>& board) {
        int x_count = 0, o_count = 0;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 'X') x_count++;
                else if (board[i][j] == 'O') o_count++;
            }

        // 棋子数量必须合理：O 不多于 X，X 至多多 1
        if (o_count > x_count || x_count - o_count > 1) return false;

        // 胜利条件必须合理：不能双方都赢
        if (check_win_positions(board, 'O')) {
            if (check_win_positions(board, 'X')) return false;
            return o_count == x_count;
        }
        if (check_win_positions(board, 'X') && x_count != o_count + 1) return false;
        return true;
    }
};
