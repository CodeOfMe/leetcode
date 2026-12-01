// 1036. Escape a Large Maze
import java.util.*;

class Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    private static long key2(int i, int j) {
        return (long) i * 1000000L + (long) j;
    }

    // check：从 start 出发的 BFS。blocked 至多 nblk 个格子，最多能围住 limit = nblk*(nblk-1)/2 个格子。
    // 碰到 end 返回 true；访问格子数超过 limit 说明起点没被围死，返回 true；BFS 在 limit 内耗尽则被围住，返回 false。
    private boolean check(Set<Long> blocked, int nblk, int[] start, int[] end) {
        int si = start[0], sj = start[1];
        int ti = end[0], tj = end[1];
        if (si == ti && sj == tj) return true;

        int limit = nblk * (nblk - 1) / 2; // 最多能被围住的格子数

        Deque<Long> q = new ArrayDeque<>();
        q.add(key2(si, sj));
        Set<Long> vis = new HashSet<>();
        vis.add(key2(si, sj));

        while (!q.isEmpty()) {
            long cur = q.poll();
            int i = (int) (cur / 1000000L);
            int j = (int) (cur % 1000000L);
            for (int d = 0; d < 4; d++) {
                int x = i, y = j;
                if (d == 0) x++;
                else if (d == 1) x--;
                else if (d == 2) y++;
                else y--;
                if (x < 0 || x >= 1000000 || y < 0 || y >= 1000000) continue;
                long key = key2(x, y);
                if (vis.contains(key) || blocked.contains(key)) continue;
                if (x == ti && y == tj) return true; // 到达终点
                vis.add(key);
                if (vis.size() > limit) return true; // 没被围死
                q.add(key);
            }
        }
        return false; // BFS 在 limit 内耗尽，被围住
    }

    public boolean isEscapePossible(int[][] blocked, int[] source, int[] target) {
        if (blocked.length == 0) return true; // 没有被阻塞的格子，直接可达

        Set<Long> bset = new HashSet<>();
        for (int[] b : blocked) bset.add(key2(b[0], b[1]));
        int nblk = bset.size(); // 去重后的 blocked 数量

        return check(bset, nblk, source, target) && check(bset, nblk, target, source);
    }
}
