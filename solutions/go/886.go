// 886. Possible Bipartition
package sol

func possibleBipartition(n int, dislikes [][]int) bool {
    // group 记录分组，disliked 为不喜欢邻接集合
    group := make([]int, n+1)
    for i := range group {
        group[i] = i
    }
    disliked := map[int]map[int]bool{}
    for _, d := range dislikes {
        a, b := d[0], d[1]
        if disliked[a] == nil {
            disliked[a] = map[int]bool{}
        }
        if disliked[b] == nil {
            disliked[b] = map[int]bool{}
        }
        disliked[a][b] = true
        disliked[b][a] = true
    }

    // 递归 merge：把 node 划到组 p，冲突返回 false
    var mergeNode func(node, p int) bool
    mergeNode = func(node, p int) bool {
        group[node] = p
        for v := range disliked[node] {
            if group[v] == p || (group[v] == v && !mergeNode(v, -p)) {
                return false
            }
        }
        return true
    }

    for i := 1; i <= n; i++ {
        if group[i] == i && !mergeNode(i, 2001) {
            return false
        }
    }
    return true
}
