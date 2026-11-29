// 685. Redundant Connection II
import java.util.*;
class Solution {
    int[] parent;
    int rootFind(int i) { return parent[i] == i ? i : rootFind(parent[i]); }

    public int[] findRedundantDirectedConnection(int[][] edges) {
        int n = edges.length;
        // a==0 代表 Python 中的 None
        int a = 0, b = 0, c = 0;
        parent = new int[n + 1];
        for (int i = 0; i < n; i++) {
            int v = edges[i][1];
            if (parent[v] != 0) {
                a = parent[v];
                b = edges[i][0];
                c = v;
                edges[i][0] = 0; // 把重复边起点置 0
            } else {
                parent[v] = edges[i][0];
            }
        }
        for (int i = 0; i <= n; i++) parent[i] = i;

        for (int i = 0; i < n; i++) {
            int u = edges[i][0], v = edges[i][1];
            if (u != 0) {
                if (rootFind(u) == v) {
                    if (a != 0) return new int[]{a, c};
                    return new int[]{u, v};
                }
                parent[v] = u;
            }
        }
        return new int[]{b, c};
    }
}
