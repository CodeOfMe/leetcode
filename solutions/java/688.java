// 688. Knight Probability in Chessboard
import java.util.*;
class Solution {
    int N, K;
    double[][][] memo;

    // 概率 p 由层数唯一决定（每层除以 8），可用 (i,j,k) 作记忆键
    double dfs(int i, int j, double p, int k) {
        if (i >= 0 && i < N && j >= 0 && j < N && k < K) {
            double sm = 0;
            int[] dx = {-1, -2, -2, -1, 1, 2, 2, 1};
            int[] dy = {-2, -1, 1, 2, 2, 1, -1, -2};
            for (int d = 0; d < 8; d++) {
                int ni = i + dx[d], nj = j + dy[d];
                boolean inb = (ni >= 0 && ni < N && nj >= 0 && nj < N);
                if (inb && memo[ni][nj][k] >= 0) {
                    sm += memo[ni][nj][k];
                } else {
                    double val = dfs(ni, nj, p / 8, k + 1);
                    if (inb) memo[ni][nj][k] = val;
                    sm += val;
                }
            }
            return sm;
        }
        return (i >= 0 && i < N && j >= 0 && j < N) ? p : 0.0;
    }

    public double knightProbability(int n, int k, int r, int c) {
        N = n; K = k;
        memo = new double[N][N][K + 1];
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                Arrays.fill(memo[i][j], -1.0);
        return dfs(r, c, 1.0, 0);
    }
}
