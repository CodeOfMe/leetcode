// 419. Battleships in a Board
#include "common.h"

// 统计海图上战舰数量：每艘战舰的左上角（其上方和左方都不是 'X'）计一次。
int countBattleships(char** board, int boardSize, int* boardColSize) {
    int cnt = 0;
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardColSize[i]; j++) {
            // 当前位置是 'X'，且上方不是 'X'、左方不是 'X'，则是一艘新战舰的起点
            if (board[i][j] == 'X'
                && (i == 0 || board[i - 1][j] == '.')
                && (j == 0 || board[i][j - 1] == '.')) {
                cnt++;
            }
        }
    }
    return cnt;
}
