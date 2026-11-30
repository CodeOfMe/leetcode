// 399. Evaluate Division
package sol

// 把变量看作节点、比值看作有向边，构图后从每个未访问变量出发做 DFS，
// 记录任意可达变量对的比值。忠实移植 Python 里 explore 的递归思路。

// pairKey 用分隔符把变量对拼成字符串 key（变量名不含 \x01）
func pairKey(a, b string) string { return a + "\x01" + b }

func calcEquation(equations [][]string, values []float64, queries [][]string) []float64 {
    edges := map[string]map[string]bool{} // 邻接表（边集合）
    vals := map[string]float64{}          // 比值字典
    results := map[string]float64{}       // 结果存储
    visited := map[string]bool{}          // 已访问的节点集合

    // explore 递归查找两变量之间的比值。r 为当前路径乘积，q 为当前路径节点集合避免重复。
    var explore func(x, y string, r float64, q map[string]bool)
    explore = func(x, y string, r float64, q map[string]bool) {
        results[pairKey(x, y)] = r
        for z := range edges[y] {
            if !q[z] {
                rr := r * vals[pairKey(y, z)]
                results[pairKey(x, z)] = rr
                results[pairKey(z, x)] = 1.0 / rr
                q[z] = true
                explore(x, z, rr, q)
                delete(q, z)
            }
        }
    }

    // 构建图结构与比值字典
    for i, eq := range equations {
        a, b := eq[0], eq[1]
        if edges[a] == nil {
            edges[a] = map[string]bool{}
        }
        if edges[b] == nil {
            edges[b] = map[string]bool{}
        }
        edges[a][b] = true
        edges[b][a] = true
        vals[pairKey(a, b)] = values[i]
        vals[pairKey(b, a)] = 1.0 / values[i]
    }

    // 遍历每个方程中的变量，对未访问者发起一次 explore
    for _, eq := range equations {
        for _, p := range eq {
            if !visited[p] {
                visited[p] = true
                explore(p, p, 1.0, map[string]bool{p: true})
            }
        }
    }

    // 查询处理：不存在则返回 -1.0
    res := []float64{}
    for _, q := range queries {
        if v, ok := results[pairKey(q[0], q[1])]; ok {
            res = append(res, v)
        } else {
            res = append(res, -1.0)
        }
    }
    return res
}
