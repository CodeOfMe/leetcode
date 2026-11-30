// 399. Evaluate Division
import java.util.*;

// 把变量看作节点、比值看作有向边，构图后从每个未访问变量出发做 DFS，
// 记录任意可达变量对的比值。忠实移植 Python 里 explore 的递归思路。
class Solution {
    Map<String, Set<String>> edges = new HashMap<>();   // 邻接表（边集合）
    Map<String, Double> vals = new HashMap<>();         // 比值字典，key = a + "\u0001" + b
    Map<String, Double> results = new HashMap<>();      // 结果字典
    Set<String> visited = new HashSet<>();              // 已访问的节点集合

    static String key(String a, String b) { return a + "\u0001" + b; }

    // 递归查找两变量之间的比值关系。r 为当前路径乘积，q 为当前路径节点集合避免重复。
    void explore(String x, String y, double r, Set<String> q) {
        results.put(key(x, y), r);
        for (String z : edges.getOrDefault(y, new HashSet<>())) {
            if (!q.contains(z)) {
                double rr = r * vals.get(key(y, z));
                results.put(key(x, z), rr);
                results.put(key(z, x), 1.0 / rr);
                q.add(z);
                explore(x, z, rr, q);
                q.remove(z);
            }
        }
    }

    public double[] calcEquation(List<List<String>> equations, double[] values, List<List<String>> queries) {
        // 构建图结构与比值字典
        for (int i = 0; i < equations.size(); i++) {
            String a = equations.get(i).get(0);
            String b = equations.get(i).get(1);
            edges.computeIfAbsent(a, k -> new HashSet<>()).add(b);
            edges.computeIfAbsent(b, k -> new HashSet<>()).add(a);
            vals.put(key(a, b), values[i]);
            vals.put(key(b, a), 1.0 / values[i]);
        }

        // 遍历每个方程中的变量，对未访问者发起一次 explore
        for (List<String> eq : equations) {
            for (String p : eq) {
                if (!visited.contains(p)) {
                    visited.add(p);
                    explore(p, p, 1.0, new HashSet<>(Collections.singletonList(p)));
                }
            }
        }

        // 查询处理：不存在则返回 -1.0
        double[] res = new double[queries.size()];
        for (int i = 0; i < queries.size(); i++) {
            String k = key(queries.get(i).get(0), queries.get(i).get(1));
            res[i] = results.containsKey(k) ? results.get(k) : -1.0;
        }
        return res;
    }
}
