// 797. All Paths From Source to Target
import java.util.*;
class Solution {
    List<List<Integer>> res;

    public List<List<Integer>> allPathsSourceTarget(int[][] graph) {
        // graph: 邻接表表示的图；i: 当前处理节点索引；q: 从源点到当前节点的路径
        res = new ArrayList<>();
        dfs(graph, 0, new ArrayList<>(Arrays.asList(0)));
        return res;
    }

    private void dfs(int[][] graph, int i, List<Integer> q) {
        if (i == graph.length - 1) {
            // 当到达目标节点时，将当前路径添加到结果中
            res.add(new ArrayList<>(q));
        }
        for (int index : graph[i]) {
            // 对于当前节点的所有邻居，递归寻找路径
            List<Integer> nq = new ArrayList<>(q);
            nq.add(index);
            dfs(graph, index, nq);
        }
    }
}
