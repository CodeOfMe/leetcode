// 51. N-Queens
#include "common.h"
class Solution {
public:
    // 用位掩码回溯，掩码位为 1 表示该位置仍可放置(与原 Python 的写法一致)。
    // left_diag 对应主对角线 i+j，right_diag 对应副对角线 n-1+i-j。
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        vector<string> board(n, string(n, '.'));
        dfs(n, 0, (1 << (2 * n)) - 1, (1 << (2 * n)) - 1, (1 << n) - 1, board, result);
        return result;
    }

private:
    void dfs(int n, int i, int left_diag, int right_diag, int col,
             vector<string>& board, vector<vector<string>>& result) {
        if (i == n) {
            result.push_back(board);
            return;
        }
        for (int j = 0; j < n; j++) {
            if ((col & (1 << j)) && (left_diag & (1 << (i + j))) &&
                (right_diag & (1 << (n - 1 + i - j)))) {
                // 放置皇后并把对应位置标记为不可用
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));

                board[i] = string(j, '.') + "Q" + string(n - j - 1, '.');
                dfs(n, i + 1, left_diag, right_diag, col, board, result);

                // 回溯
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));
            }
        }
    }
};
