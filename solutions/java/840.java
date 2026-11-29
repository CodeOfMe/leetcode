// 840. Magic Squares In Grid
import java.util.*;
class Solution {
    public int numMagicSquaresInside(int[][] grid) {
        int res = 0;
        int R = grid.length, C = grid.length == 0 ? 0 : grid[0].length;
        for (int i = 0; i + 2 < R; i++)
            for (int j = 0; j + 2 < C; j++) {
                int s0 = grid[i][j] + grid[i][j + 1] + grid[i][j + 2];
                int s1 = grid[i + 1][j] + grid[i + 1][j + 1] + grid[i + 1][j + 2];
                int s2 = grid[i + 2][j] + grid[i + 2][j + 1] + grid[i + 2][j + 2];
                int c0 = grid[i][j] + grid[i + 1][j] + grid[i + 2][j];
                int c1 = grid[i][j + 1] + grid[i + 1][j + 1] + grid[i + 2][j + 1];
                int c2 = grid[i][j + 2] + grid[i + 1][j + 2] + grid[i + 2][j + 2];
                int d1 = grid[i][j] + grid[i + 1][j + 1] + grid[i + 2][j + 2];
                int d2 = grid[i + 2][j] + grid[i + 1][j + 1] + grid[i][j + 2];
                if (s0 == s1 && s1 == s2 && s2 == c0 && c0 == c1 && c1 == c2 && c2 == d1 && d1 == d2) {
                    // 数字必须是 1..9 各出现一次
                    boolean[] seen = new boolean[16];
                    boolean ok = true;
                    for (int a = 0; a < 3 && ok; a++)
                        for (int b = 0; b < 3 && ok; b++) {
                            int v = grid[i + a][j + b];
                            if (v < 1 || v > 9 || seen[v]) ok = false;
                            else seen[v] = true;
                        }
                    if (ok) res++;
                }
            }
        return res;
    }
}
