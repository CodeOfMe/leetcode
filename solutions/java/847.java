// 847. Shortest Path Visiting All Nodes
import java.util.*;
class Solution {
    // 多源 BFS：状态为 (节点, 已访问节点位掩码)。从每个节点出发，
    // 第一次到达掩码全 1 的步数即答案。
    public int shortestPathLength(int[][] graph) {
        int n = graph.length;
        int finalState = (1 << n) - 1;
        Deque<int[]> q = new ArrayDeque<>();          // {node, steps, state}
        Set<Long> memo = new HashSet<>();             // (state, node) 打包成 long
        for (int i = 0; i < n; i++) {
            q.add(new int[]{i, 0, 1 << i});
            memo.add(((long) (1 << i) << 32) | i);
        }
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int node = cur[0], steps = cur[1], state = cur[2];
            if (state == finalState) return steps;
            for (int v : graph[node]) {
                int ns = state | (1 << v);
                long key = ((long) ns << 32) | v;
                if (memo.add(key)) {
                    q.add(new int[]{v, steps + 1, ns});
                }
            }
        }
        return 0;
    }
}
