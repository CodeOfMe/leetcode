// 36. Valid Sudoku
#include "common.h"

// 用行、列、宫三组掩码记录数字出现情况，重复即无效
bool isValidSudoku(char** board, int boardSize, int* boardColSize) {
    int rows[9], cols[9], triples[9];
    for (int k = 0; k < 9; k++) { rows[k] = 0; cols[k] = 0; triples[k] = 0; }

    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardColSize[i]; j++) {
            char c = board[i][j];
            if (c != '.') {
                int bit = 1 << (c - '1');
                int t = (i / 3) * 3 + (j / 3);
                if (rows[i] & bit) return false;
                if (cols[j] & bit) return false;
                if (triples[t] & bit) return false;
                rows[i] |= bit;
                cols[j] |= bit;
                triples[t] |= bit;
            }
        }
    }
    return true;
}
