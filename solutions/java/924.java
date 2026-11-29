// 924. Minimize Malware Spread
import java.util.*;
class Solution {
    int[][] g;
    int[] nodes;

    void dfs(int i) {
        nodes[i] = 1;
        for (int j = 0; j < g[i].length; j++)
            if (g[i][j] != 0 && nodes[j] == 0) dfs(j);
    }

    // 找到移除后能减少最多感染节点的初始节点；若无则返回最小的初始节点
    public int minMalwareSpread(int[][] graph, int[] initial) {
        g = graph;
        int n = graph.length;
        boolean[] initials = new boolean[n];
        TreeSet<Integer> initialSet = new TreeSet<>();
        for (int v : initial) { initials[v] = true; initialSet.add(v); }

        // rank: 连通分量大小 -> 唯一初始感染节点（首个即最小节点）
        ArrayList<Integer> rankSize = new ArrayList<>(), rankNode = new ArrayList<>();

        for (int node : initialSet) {
            nodes = new int[n];
            dfs(node);
            // 检查当前节点是否是该连通分量内唯一的初始感染节点
            int sz = 0, initCount = 0;
            for (int i = 0; i < n; i++) if (nodes[i] == 1) { sz++; if (initials[i]) initCount++; }
            if (initCount == 1) {
                if (!rankSize.contains(sz)) { rankSize.add(sz); rankNode.add(node); }
            }
        }
        if (rankSize.isEmpty()) return initialSet.first();   // 最小初始节点
        int best = rankNode.get(0), bestSz = rankSize.get(0);
        for (int r = 1; r < rankSize.size(); r++)
            if (rankSize.get(r) > bestSz) { bestSz = rankSize.get(r); best = rankNode.get(r); }
        return best;
    }
}
