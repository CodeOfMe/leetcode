// 928. Minimize Malware Spread II
import java.util.*;
class Solution {
    int[][] g;
    int[] initials;   // 是否初始感染
    int[] seen;       // 当前 dfs 访问集（对应 Python 闭包里的 seen）

    // 返回 true 表示从 i 出发能到达的"未访问"区域内不含任何初始感染节点
    boolean dfs(int i) {
        seen[i] = 1;
        for (int j = 0; j < g[i].length; j++) {
            if (g[i][j] != 0 && seen[j] == 0) {
                boolean cond;
                if (initials[j] == 1) cond = true;     // j in initials
                else cond = !dfs(j);                    // not dfs(j)
                if (cond) return false;                 // any(...) 命中
            }
        }
        return true;
    }

    // 找到移除后能减少最多感染节点的初始节点
    public int minMalwareSpread(int[][] graph, int[] initial) {
        g = graph;
        int n = graph.length;
        initials = new int[n];
        for (int v : initial) initials[v] = 1;
        int res = Arrays.stream(initial).min().getAsInt();
        TreeSet<Integer> initialSet = new TreeSet<>();
        for (int v : initial) initialSet.add(v);

        int mx = 1;
        for (int node : initialSet) {           // 已按升序遍历
            boolean[] impact = new boolean[n];
            int impactCount = 0;
            for (int j = 0; j < n; j++) {
                seen = new int[n];               // seen = {node}
                seen[node] = 1;
                if (g[node][j] != 0 && initials[j] == 0 && dfs(j)) {
                    for (int i = 0; i < n; i++)
                        if (seen[i] == 1 && !impact[i]) { impact[i] = true; impactCount++; }
                }
            }
            if (impactCount > mx) { res = node; mx = impactCount; }
        }
        return res;
    }
}
