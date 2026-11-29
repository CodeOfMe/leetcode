// 79. Word Search
import java.util.*;
class Solution {
    private int m, n, o;
    private char[][] board;
    private String word;
    private boolean[][] visited;

    // 深度优先搜索：从 (i,j) 出发匹配 word[k]，visited 标记已访问坐标
    private boolean explore(int i, int j, int k) {
        int[] dx = {-1, 0, 1, 0};
        int[] dy = {0, -1, 0, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (k >= o) return true;
            if (0 <= x && x < m && 0 <= y && y < n &&
                board[x][y] == word.charAt(k) && !visited[x][y]) {
                visited[x][y] = true;
                if (explore(x, y, k + 1)) return true;
                visited[x][y] = false;   // 回溯
            }
        }
        return false;
    }

    public boolean exist(char[][] board, String word) {
        this.board = board;
        this.word = word;
        m = board.length;
        n = m > 0 ? board[0].length : 0;
        o = word.length();
        if (o == 0) return true;
        visited = new boolean[m][n];
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (board[i][j] == word.charAt(0)) {
                    visited[i][j] = true;
                    if (explore(i, j, 1)) return true;
                    visited[i][j] = false;
                }
        return false;
    }
}
