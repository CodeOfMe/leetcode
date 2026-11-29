// 529. Minesweeper
import java.util.*;
class Solution {
    // 忠实移植 Python 的 explore 深度优先搜索。
    char[][] board;
    int m, n;
    boolean[][] visited;

    void explore(int i, int j) {
        visited[i][j] = true;
        if (board[i][j] == 'M') {
            board[i][j] = 'X';                 // 地雷翻开
            return;
        }
        int[] di = {-1, 1, 0, 0, -1, -1, 1, 1};
        int[] dj = {0, 0, -1, 1, -1, 1, 1, -1};
        int cnt = 0;
        int[] ai = new int[8];
        int[] aj = new int[8];
        int adjN = 0;
        for (int d = 0; d < 8; d++) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni >= 0 && ni < m && nj >= 0 && nj < n) {
                if (board[ni][nj] == 'M') cnt++;
                else if (!visited[ni][nj]) { ai[adjN] = ni; aj[adjN] = nj; adjN++; }
            }
        }
        if (cnt == 0) {
            board[i][j] = 'B';
            for (int d = 0; d < adjN; d++) explore(ai[d], aj[d]);
        } else {
            board[i][j] = (char)('0' + cnt);
        }
    }

    public char[][] updateBoard(char[][] board, int[] click) {
        this.board = board;
        m = board.length;
        n = m > 0 ? board[0].length : 0;
        visited = new boolean[m][n];
        explore(click[0], click[1]);
        return board;
    }
}
