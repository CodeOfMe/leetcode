// 947. Most Stones Removed with Same Row or Column
package sol

// 移除石子问题：DFS 统计独立岛数量，答案 = 石子数 - 岛数。
// points 存所有点；rows/cols 是行、列索引。从每个仍在 points 的点起 DFS，
// 沿同行/同列且仍在 points 的点递归，并删除访问过的点。
func removeStones(stones [][]int) int {
    type pair struct{ x, y int }
    points := map[pair]bool{}
    rows := map[int][]int{}
    cols := map[int][]int{}
    for _, s := range stones {
        points[pair{s[0], s[1]}] = true
        rows[s[0]] = append(rows[s[0]], s[1])
        cols[s[1]] = append(cols[s[1]], s[0])
    }
    var dfs func(i, j int)
    dfs = func(i, j int) {
        delete(points, pair{i, j})
        for _, y := range rows[i] {
            if points[pair{i, y}] {
                dfs(i, y)
            }
        }
        for _, x := range cols[j] {
            if points[pair{x, j}] {
                dfs(x, j)
            }
        }
    }
    island := 0
    for _, s := range stones {
        if points[pair{s[0], s[1]}] {
            dfs(s[0], s[1])
            island++
        }
    }
    return len(stones) - island
}
