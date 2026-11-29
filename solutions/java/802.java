// 802. Find Eventual Safe States
import java.util.*;
class Solution {
    int[] visited;
    int[][] graph;
    List<Integer> res;

    public List<Integer> eventualSafeNodes(int[][] graph) {
        this.graph = graph;
        int n = graph.length;
        // visited: -1 未访问, 0 当前路径上(不安全), 1 已确认安全
        visited = new int[n];
        Arrays.fill(visited, -1);
        res = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            if (visited[i] == -1) explore(i);
        }
        Collections.sort(res);
        return res;
    }

    // 返回 true 表示该节点最终会进入环（不安全）
    private boolean explore(int i) {
        visited[i] = 0;
        for (int v : graph[i]) {
            if (visited[v] == 0 || (visited[v] == -1 && explore(v))) return true;
        }
        visited[i] = 1;
        res.add(i);
        return false;
    }
}
