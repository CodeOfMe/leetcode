// 419. Battleships in a Board
#include "common.h"

class Solution {
public:
    // 统计海图上战舰数量：每艘战舰的左上角（其上方和左方都不是 'X'）计一次。
    int countBattleships(vector<vector<char>>& board) {
        int m = (int)board.size();
        if (m == 0) return 0;
        int n = (int)board[0].size();
        int cnt = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                // 当前位置是 'X'，且上方和左方都不是 'X'，则是一艘新战舰的起点
                if (board[i][j] == 'X'
                    && (i == 0 || board[i - 1][j] == '.')
                    && (j == 0 || board[i][j - 1] == '.'))
                    cnt++;
        return cnt;
    }
};
