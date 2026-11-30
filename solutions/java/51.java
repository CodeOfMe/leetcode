// 51. N-Queens
import java.util.*;
class Solution {
    public List<List<String>> solveNQueens(int n) {
        // 用位掩码回溯，掩码位为 1 表示该位置仍可放置(与原 Python 的写法一致)。
        // left_diag 对应主对角线 i+j，right_diag 对应副对角线 n-1+i-j。
        List<List<String>> result = new ArrayList<>();
        char[][] board = new char[n][n];
        for (int r = 0; r < n; r++) Arrays.fill(board[r], '.');
        dfs(n, 0, (1 << (2 * n)) - 1, (1 << (2 * n)) - 1, (1 << n) - 1, board, result);
        return result;
    }

    private void dfs(int n, int i, int left_diag, int right_diag, int col,
                     char[][] board, List<List<String>> result) {
        if (i == n) {
            List<String> sol = new ArrayList<>();
            for (int r = 0; r < n; r++) sol.add(new String(board[r]));
            result.add(sol);
            return;
        }
        for (int j = 0; j < n; j++) {
            if ((col & (1 << j)) != 0 && (left_diag & (1 << (i + j))) != 0
                    && (right_diag & (1 << (n - 1 + i - j))) != 0) {
                // 放置皇后并把对应位置标记为不可用
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));

                for (int c = 0; c < n; c++) board[i][c] = (c == j) ? 'Q' : '.';
                dfs(n, i + 1, left_diag, right_diag, col, board, result);

                // 回溯
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));
            }
        }
    }
}
