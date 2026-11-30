// 827. Making A Large Island
import java.util.*;
class Solution {
    // 先给每个岛屿编号并统计面积（DFS 迭代避免深递归），再对每个水格尝试填成陆地，
    // 合并其相邻的不同岛屿面积 +1，取最大。
    public int largestIsland(int[][] grid) {
        int n = grid.length;
        int[][] lab = new int[n][n];
        int[] cnt = new int[n * n + 2];
        int[] dx = {-1, 0, 1, 0};
        int[] dy = {0, -1, 0, 1};

        int curr = 0;
        Deque<int[]> stk = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && lab[i][j] == 0) {
                    curr++;
                    stk.clear();
                    stk.push(new int[]{i, j});
                    lab[i][j] = curr;
                    while (!stk.isEmpty()) {
                        int[] c = stk.pop();
                        cnt[curr]++;
                        for (int d = 0; d < 4; d++) {
                            int nx = c[0] + dx[d], ny = c[1] + dy[d];
                            if (nx >= 0 && nx < n && ny >= 0 && ny < n &&
                                grid[nx][ny] == 1 && lab[nx][ny] == 0) {
                                lab[nx][ny] = curr;
                                stk.push(new int[]{nx, ny});
                            }
                        }
                    }
                }
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    res = Math.max(res, cnt[lab[i][j]]);
                } else {
                    HashSet<Integer> adj = new HashSet<>();
                    for (int d = 0; d < 4; d++) {
                        int nx = i + dx[d], ny = j + dy[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                            adj.add(lab[nx][ny]);
                        }
                    }
                    int sum = 1;
                    for (int id : adj) sum += cnt[id];
                    res = Math.max(res, sum);
                }
            }
        }
        return res;
    }
}
