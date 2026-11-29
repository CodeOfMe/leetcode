// 36. Valid Sudoku
#include "common.h"
class Solution {
public:
    // 用行、列、宫三组集合记录数字出现情况，重复即无效
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<char> rows[9], cols[9], triples[9];
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                char c = board[i][j];
                if (c != '.') {
                    if (rows[i].count(c) || cols[j].count(c) || triples[(i / 3) * 3 + (j / 3)].count(c))
                        return false;
                    rows[i].insert(c);
                    cols[j].insert(c);
                    triples[(i / 3) * 3 + (j / 3)].insert(c);
                }
            }
        }
        return true;
    }
};
