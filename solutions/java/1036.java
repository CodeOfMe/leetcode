// 1036. Escape a Large Maze
import java.util.*;

class Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    private static long key2(int i, int j) {
        return (long) i * 1000000L + (long) j;
    }

    // check：从 start 出发的分层 BFS，最多扩展 blocked.size() 层。
    // 某一层里碰到 end 就返回 true；层数耗尽或队列空仍未碰到就返回 false。
    private boolean check(Set<Long> blocked, int[] start, int[] end) {
        int si = start[0], sj = start[1];
        int ti = end[0], tj = end[1];

        int level = 0;
        Deque<Long> q = new ArrayDeque<>();
        q.add(key2(si, sj));
        Set<Long> vis = new HashSet<>();

        while (!q.isEmpty()) {
            int layerSize = q.size(); // 本层处理的个数
            for (int k = 0; k < layerSize; k++) {
                long cur = q.poll();
                int i = (int) (cur / 1000000L);
                int j = (int) (cur % 1000000L);
                if (i == ti && j == tj) return true; // 到达终点

                for (int d = 0; d < 4; d++) {
                    int x = i, y = j;
                    if (d == 0) x++;
                    else if (d == 1) x--;
                    else if (d == 2) y++;
                    else y--;
                    if (x < 0 || x >= 1000000 || y < 0 || y >= 1000000) continue;
                    long key = key2(x, y);
                    if (vis.contains(key) || blocked.contains(key)) continue;
                    vis.add(key);
                    q.add(key);
                }
            }
            level++;
            if (level == blocked.size()) break; // 步数达到 blocked 数量，提前终止
        }
        return false; // 队列空（或层数耗尽）都没到终点
    }

    public boolean isEscapePossible(int[][] blocked, int[] source, int[] target) {
        if (blocked.length == 0) return true; // 没有被阻塞的格子，直接可达

        Set<Long> bset = new HashSet<>();
        for (int[] b : blocked) bset.add(key2(b[0], b[1]));

        return check(bset, source, target) && check(bset, target, source);
    }
}
