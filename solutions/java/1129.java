// 1129. Shortest Path with Alternating Colors
import java.util.*;
class Solution {
    static final int INF = 1 << 30; // 对应 float('inf')
    List<Integer>[][] edge;         // edge[i][0] 红色出边, edge[i][1] 蓝色出边
    int[][] res;                    // res[i][mod] 最短步数

    // 从节点 i、颜色 mod 出发，步数 cnt（对应 Python 的 dfs）
    void dfs(int i, int mod, int cnt) {
        res[i][mod] = cnt;
        for (int v : edge[i][mod])
            if (cnt < res[v][1 - mod]) dfs(v, 1 - mod, cnt + 1);
    }

    @SuppressWarnings("unchecked")
    public int[] shortestAlternatingPaths(int n, int[][] red_edges, int[][] blue_edges) {
        edge = new List[n][2];
        res = new int[n][2];
        for (int i = 0; i < n; i++) {
            edge[i][0] = new ArrayList<>();
            edge[i][1] = new ArrayList<>();
            res[i][0] = INF; res[i][1] = INF;
        }
        for (int[] e : red_edges) edge[e[0]][0].add(e[1]);
        for (int[] e : blue_edges) edge[e[0]][1].add(e[1]);
        dfs(0, 0, 0); // 红色起点
        dfs(0, 1, 0); // 蓝色起点
        int[] out = new int[n];
        for (int i = 0; i < n; i++) {
            int mn = Math.min(res[i][0], res[i][1]);
            out[i] = (mn != INF) ? mn : -1;
        }
        return out;
    }
}
