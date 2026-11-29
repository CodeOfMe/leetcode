// 785. Is Graph Bipartite?
import java.util.*;
class Solution {
    // 深度优先搜索：给邻接点分配相反的"侧"，若发现同侧冲突返回 false
    private boolean dfs(int node, int[] side, int[][] graph) {
        for (int v : graph[node]) {
            if (side[v] == 0) {
                side[v] = -side[node];
                if (!dfs(v, side, graph)) return false;
            } else if (side[v] == side[node]) {
                return false;
            }
        }
        return true;
    }

    // 判断图是否为二分图
    public boolean isBipartite(int[][] graph) {
        int[] side = new int[graph.length];   // 0 表示未访问
        for (int i = 0; i < graph.length; i++) {
            if (side[i] == 0) side[i] = 1;
            if (!dfs(i, side, graph)) return false;
        }
        return true;
    }
}
