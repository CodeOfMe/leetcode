// 1129. Shortest Path with Alternating Colors
package sol

func shortestAlternatingPaths(n int, redEdges [][]int, blueEdges [][]int) []int {
    const INF = 1 << 30 // 对应 float('inf')
    // edge[i][0] 红色出边, edge[i][1] 蓝色出边
    edge := make([][2][]int, n)
    res := make([][2]int, n)
    for i := 0; i < n; i++ {
        res[i] = [2]int{INF, INF}
    }
    for _, e := range redEdges {
        edge[e[0]][0] = append(edge[e[0]][0], e[1])
    }
    for _, e := range blueEdges {
        edge[e[0]][1] = append(edge[e[0]][1], e[1])
    }

    // 从节点 i、颜色 mod 出发，步数 cnt（对应 Python 的 dfs）
    var dfs func(i, mod, cnt int)
    dfs = func(i, mod, cnt int) {
        res[i][mod] = cnt
        for _, v := range edge[i][mod] {
            if cnt < res[v][1-mod] {
                dfs(v, 1-mod, cnt+1)
            }
        }
    }

    dfs(0, 0, 0) // 红色起点
    dfs(0, 1, 0) // 蓝色起点

    out := make([]int, n)
    for i := 0; i < n; i++ {
        mn := res[i][0]
        if res[i][1] < mn {
            mn = res[i][1]
        }
        if mn != INF {
            out[i] = mn
        } else {
            out[i] = -1
        }
    }
    return out
}
