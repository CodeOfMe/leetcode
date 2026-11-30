// 130. Surrounded Regions
import java.util.*;

class Solution {
    // 深度优先搜索，把与边界 'O' 相连的 'O' 标记为 'S'（Safe）
    void explore(char[][] board, int m, int n, int i, int j) {
        board[i][j] = 'S';
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (0 <= x && x < m && 0 <= y && y < n && board[x][y] == 'O')
                explore(board, m, n, x, y);
        }
    }

    // 原地修改 board：先把边界相连的 'O' 标成 'S'，剩余 'O' 变 'X'，最后 'S' 还原为 'O'
    public void solve(char[][] board) {
        int m = board.length;
        int n = m > 0 ? board[0].length : 0;
        if (m == 0 || n == 0) return;

        // 遍历四个边界，把 'O' 及其相连的 'O' 标记为 'S'
        int lim = Math.max(m, n);
        for (int i = 0; i < lim; i++) {
            if (i < m && board[i][0] == 'O')      explore(board, m, n, i, 0);
            if (i < m && board[i][n - 1] == 'O')  explore(board, m, n, i, n - 1);
            if (i < n && board[0][i] == 'O')      explore(board, m, n, 0, i);
            if (i < n && board[m - 1][i] == 'O')  explore(board, m, n, m - 1, i);
        }

        // 剩余的 'O' 全部变 'X'，'S' 还原为 'O'
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'S') board[i][j] = 'O';
                else if (board[i][j] == 'O') board[i][j] = 'X';
            }
    }
}
