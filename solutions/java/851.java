// 851. Loud and Rich
import java.util.*;

class Solution {
    List<List<Integer>> edges;
    int[] memo;
    int[] res;
    int[] quiet;

    // DFS + 记忆化：返回节点 i 及其所有更富有邻居中安静值最小的人
    private int explore(int i) {
        if (memo[i] != -1) return memo[i];
        int curMin = i;
        for (int v : edges.get(i)) {
            int cur = explore(v);
            if (quiet[cur] < quiet[curMin]) curMin = cur;
        }
        res[i] = memo[i] = curMin;
        return curMin;
    }

    public int[] loudAndRich(int[][] richer, int[] quiet) {
        int n = quiet.length;
        this.quiet = quiet;
        edges = new ArrayList<>();
        for (int i = 0; i < n; i++) edges.add(new ArrayList<>());
        memo = new int[n];
        Arrays.fill(memo, -1);
        res = new int[n];
        for (int i = 0; i < n; i++) res[i] = i;
        // edges[p] 收集所有比 p 富有的人
        for (int[] rp : richer) edges.get(rp[1]).add(rp[0]);
        for (int i = 0; i < n; i++) explore(i);
        return res;
    }
}
