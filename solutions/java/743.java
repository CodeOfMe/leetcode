// 743. Network Delay Time
import java.util.*;
class Solution {
    public int networkDelayTime(int[][] times, int N, int K) {
        // 邻接表 + 优先队列（小顶堆）实现 Dijkstra，还原 Python 的 heapq 解法
        Map<Integer, List<int[]>> adj = new HashMap<>();
        for (int[] e : times)
            adj.computeIfAbsent(e[0], x -> new ArrayList<>()).add(new int[]{e[1], e[2]});

        PriorityQueue<int[]> q = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        q.offer(new int[]{0, K});
        Map<Integer, Integer> t = new HashMap<>(); // 已确定最短时间的节点

        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int time = cur[0], node = cur[1];
            if (t.containsKey(node)) continue;
            t.put(node, time); // 记录当前节点最短时间
            for (int[] vw : adj.getOrDefault(node, Collections.emptyList()))
                q.offer(new int[]{time + vw[1], vw[0]}); // 更新邻接节点入队
        }
        // 所有节点都可达时返回最长时间，否则 -1
        if (t.size() != N) return -1;
        int ans = 0;
        for (int v : t.values()) ans = Math.max(ans, v);
        return ans;
    }
}
