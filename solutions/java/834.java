// 834. Sum of Distances in Tree
import java.util.*;
class Solution {
    List<List<Integer>> tree;
    int[] res, cnt;

    public int[] sumOfDistancesInTree(int N, int[][] edges) {
        tree = new ArrayList<>();
        for (int i = 0; i < N; i++) tree.add(new ArrayList<>());
        res = new int[N];
        cnt = new int[N];
        Arrays.fill(cnt, 1);
        for (int[] e : edges) { tree.get(e[0]).add(e[1]); tree.get(e[1]).add(e[0]); }
        dfs(0, -1);
        dfs2(0, -1);
        return res;
    }
    void dfs(int root, int pre) {
        for (int i : tree.get(root)) if (i != pre) {
            dfs(i, root);
            cnt[root] += cnt[i]; // 累计子树节点数
            res[root] += res[i] + cnt[i];
        }
    }
    void dfs2(int root, int pre) {
        for (int i : tree.get(root)) if (i != pre) {
            res[i] = res[root] - cnt[i] + tree.size() - cnt[i];
            dfs2(i, root);
        }
    }
}
