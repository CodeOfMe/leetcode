// 864. Shortest Path to Get All Keys
import java.util.*;
class Solution {
    // 状态压缩 BFS（优先队列按步数），找收集所有钥匙的最短路径
    public int shortestPathAllKeys(String[] grid) {
        int m = grid.length, n = grid[0].length(), fin = 0, si = 0, sj = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                char ch = grid[i].charAt(j);
                if (ch >= 'a' && ch <= 'f') fin |= 1 << (ch - 'a');
                else if (ch == '@') { si = i; sj = j; }
            }
        // 优先队列元素 int[]{moves, x, y, state}，按 moves 排序
        PriorityQueue<int[]> q = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        Set<String> memo = new HashSet<>();
        q.offer(new int[]{0, si, sj, 0});
        int[] dx = {-1, 1, 0, 0}, dy = {0, 0, -1, 1};

        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int moves = cur[0], i = cur[1], j = cur[2], state = cur[3];
            if (state == fin) return moves;
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                if (x < 0 || x >= m || y < 0 || y >= n) continue;
                char ch = grid[x].charAt(y);
                if (ch == '#') continue;
                // 锁门没钥匙跳过
                if (ch >= 'A' && ch <= 'F' && (state & (1 << (ch - 'A'))) == 0) continue;
                int newState = state;
                if (ch >= 'a' && ch <= 'f') newState |= 1 << (ch - 'a');
                String key = newState + "," + x + "," + y;
                if (!memo.contains(key)) {
                    memo.add(key);
                    q.offer(new int[]{moves + 1, x, y, newState});
                }
            }
        }
        return -1;
    }
}
