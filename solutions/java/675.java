// 675. Cut Off Trees for Golf Event
import java.util.*;

class Solution {
    // 用 0-1 BFS 计算从起点到终点的最短距离。向目标方向的边权 0（压入队首），
    // 远离目标的边权 1（压入队尾）。
    int hadlocks(int[][] forest, int sr, int sc, int tr, int tc) {
        int R = forest.length, C = forest[0].length;
        Set<Long> processed = new HashSet<>();
        Deque<int[]> dq = new ArrayDeque<>(); // [detours, r, c]
        dq.offer(new int[]{0, sr, sc});
        while (!dq.isEmpty()) {
            int[] cur = dq.poll();
            int detours = cur[0], r = cur[1], c = cur[2];
            long key = (long) r * C + c;
            if (!processed.contains(key)) {
                processed.add(key);
                if (r == tr && c == tc)
                    return Math.abs(sr - tr) + Math.abs(sc - tc) + 2 * detours;
                // 四个方向，closer 表示该步是否更接近目标
                int[][] dirs = {{r - 1, c, r > tr ? 1 : 0}, {r + 1, c, r < tr ? 1 : 0},
                                {r, c - 1, c > tc ? 1 : 0}, {r, c + 1, c < tc ? 1 : 0}};
                for (int[] d : dirs) {
                    int nr = d[0], nc = d[1], closer = d[2];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc] != 0) {
                        if (closer == 1)
                            dq.offerFirst(new int[]{detours, nr, nc});
                        else
                            dq.offerLast(new int[]{detours + 1, nr, nc});
                    }
                }
            }
        }
        return -1;
    }

    // 把所有树按高度排序，依次累加相邻两点间最短距离。
    public int cutOffTree(List<List<Integer>> forest) {
        int R = forest.size(), C = forest.get(0).size();
        List<int[]> trees = new ArrayList<>();
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                if (forest.get(r).get(c) > 1)
                    trees.add(new int[]{forest.get(r).get(c), r, c});
        trees.sort((a, b) -> {
            if (a[0] != b[0]) return a[0] - b[0];
            if (a[1] != b[1]) return a[1] - b[1];
            return a[2] - b[2];
        });
        // 把 List<List<Integer>> 拍平为 int[][] 以便 hadlocks 使用
        int[][] g = new int[R][C];
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) g[r][c] = forest.get(r).get(c);
        int sr = 0, sc = 0, ans = 0;
        for (int[] t : trees) {
            int d = hadlocks(g, sr, sc, t[1], t[2]);
            if (d < 0) return -1;
            ans += d;
            sr = t[1]; sc = t[2];
        }
        return ans;
    }
}
