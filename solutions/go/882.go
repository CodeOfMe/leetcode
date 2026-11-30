// 882. Reachable Nodes In Subdivided Graph
package sol

func reachableNodes(edges [][]int, m int, n int) int {
    // 邻接表 adj[i][j] = [len, left]
    type rec struct{ length, left int }
    adj := make([]map[int]*rec, n)
    for i := range adj {
        adj[i] = map[int]*rec{}
    }
    for _, e := range edges {
        a, b, l := e[0], e[1], e[2]
        adj[a][b] = &rec{l, 0}
        adj[b][a] = &rec{l, 0}
    }
    seen := make([]bool, n)

    type node struct{ i, moves, pre int }
    q := []node{{0, m, -1}}
    // BFS：逐层扩展，更新每条边可达步数上限
    for len(q) > 0 {
        newq := []node{}
        for _, it := range q {
            i, moves, pre := it.i, it.moves, it.pre
            seen[i] = true
            for j, r := range adj[i] {
                if moves > r.left {
                    r.left = moves
                    // 能穿过这条边且非前驱则继续扩展
                    if moves > r.length && j != pre {
                        newq = append(newq, node{j, moves - r.length - 1, i})
                    }
                }
            }
        }
        q = newq
    }

    // 每条边可达子节点数 = min(两端 left 之和, len)，加上已访问节点数
    ans := 0
    for _, e := range edges {
        a, b, l := e[0], e[1], e[2]
        s := adj[a][b].left + adj[b][a].left
        if s < l {
            ans += s
        } else {
            ans += l
        }
    }
    seenCnt := 0
    for i := 0; i < n; i++ {
        if seen[i] {
            seenCnt++
        }
    }
    return ans + seenCnt
}
