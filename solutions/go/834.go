// 834. Sum of Distances in Tree
package sol

func sumOfDistancesInTree(n int, edges [][]int) []int {
    tree := make([][]int, n)
    for _, e := range edges {
        tree[e[0]] = append(tree[e[0]], e[1])
        tree[e[1]] = append(tree[e[1]], e[0])
    }
    res := make([]int, n)
    cnt := make([]int, n)
    for i := range cnt {
        cnt[i] = 1
    }
    var dfs func(root, pre int)
    dfs = func(root, pre int) {
        for _, i := range tree[root] {
            if i != pre {
                dfs(i, root)
                cnt[root] += cnt[i] // 累计子树节点数
                res[root] += res[i] + cnt[i]
            }
        }
    }
    var dfs2 func(root, pre int)
    dfs2 = func(root, pre int) {
        for _, i := range tree[root] {
            if i != pre {
                res[i] = res[root] - cnt[i] + n - cnt[i]
                dfs2(i, root)
            }
        }
    }
    if n > 0 {
        dfs(0, -1)
        dfs2(0, -1)
    }
    return res
}
