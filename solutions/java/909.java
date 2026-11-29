// 909. Snakes and Ladders
import java.util.*;
class Solution {
    public int snakesAndLadders(int[][] board) {
        int n = board.length;
        int nn = n * n;
        // 构建从下往上蛇形展开的线性表示，arr[sq] 给出该格对应的棋盘值
        int[] arr = new int[nn + 1];
        for (int i = 0; i < n; i++) {
            int r = n - 1 - i;
            for (int j = 0; j < n; j++) {
                int col = (i % 2 != 0) ? (n - 1 - j) : j;
                arr[i * n + 1 + j] = board[r][col];
            }
        }

        List<Integer> q = new ArrayList<>();
        q.add(1);
        boolean[] seen = new boolean[nn + 1];
        int moves = 0;
        while (!q.isEmpty()) {
            List<Integer> nw = new ArrayList<>();
            for (int sq : q) {
                if (sq == nn) return moves;
                for (int i = 1; i <= 6; i++) {
                    int nx = sq + i;
                    if (nx <= nn && !seen[nx]) {
                        seen[nx] = true;
                        nw.add(arr[nx] == -1 ? nx : arr[nx]);
                    }
                }
            }
            q = nw;
            moves++;
        }
        return -1;
    }
}
