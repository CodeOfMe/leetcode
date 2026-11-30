// 882. Reachable Nodes In Subdivided Graph
import java.util.*;
class Solution {
    public int reachableNodes(int[][] edges, int M, int N) {
        // 邻接表 adj[i][j] = int[]{len, left}
        Map<Integer, Map<Integer, int[]>> adj = new HashMap<>();
        for (int i = 0; i < N; i++) adj.put(i, new HashMap<>());
        for (int[] e : edges) {
            int a = e[0], b = e[1], l = e[2];
            adj.get(a).put(b, new int[]{l, 0});
            adj.get(b).put(a, new int[]{l, 0});
        }
        boolean[] seen = new boolean[N];

        // 队列元素 [node, moves, pre]
        List<int[]> q = new ArrayList<>();
        q.add(new int[]{0, M, -1});
        // BFS：逐层扩展，更新每条边可达步数上限
        while (!q.isEmpty()) {
            List<int[]> newq = new ArrayList<>();
            for (int[] it : q) {
                int i = it[0], moves = it[1], pre = it[2];
                seen[i] = true;
                for (Map.Entry<Integer, int[]> en : adj.get(i).entrySet()) {
                    int j = en.getKey();
                    int[] rec = en.getValue(); // {len, left}
                    if (moves > rec[1]) {
                        rec[1] = moves;
                        // 能穿过这条边且非前驱则继续扩展
                        if (moves > rec[0] && j != pre)
                            newq.add(new int[]{j, moves - rec[0] - 1, i});
                    }
                }
            }
            q = newq;
        }

        // 每条边可达子节点数 = min(两端 left 之和, len)，加上已访问节点数
        int ans = 0;
        for (int[] e : edges) {
            int a = e[0], b = e[1], l = e[2];
            ans += Math.min(adj.get(a).get(b)[1] + adj.get(b).get(a)[1], l);
        }
        int seenCnt = 0;
        for (int i = 0; i < N; i++) if (seen[i]) seenCnt++;
        return ans + seenCnt;
    }
}
