// 684. Redundant Connection
import java.util.*;
class Solution {
    int[] parent;
    int findRoot(int x) {
        if (parent[x] == 0) return x;
        parent[x] = findRoot(parent[x]); // 路径压缩
        return parent[x];
    }
    public int[] findRedundantConnection(int[][] edges) {
        parent = new int[edges.length + 1];
        int[] res = {0, 0};
        for (int[] e : edges) {
            int x = e[0], y = e[1];
            int rx = findRoot(x - 1), ry = findRoot(y - 1);
            if (rx != ry) parent[rx] = ry; // 合并
            else res = new int[]{x, y};    // 合并失败即冗余边
        }
        return res;
    }
}
