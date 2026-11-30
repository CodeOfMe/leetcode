// 994. Rotting Oranges
package sol

func orangesRotting(grid [][]int) int {
    // 多源 BFS 模拟腐烂传播，每轮把相邻新鲜橘子感染，时间 +1。
    m, n := len(grid), len(grid[0])
    type pos struct{ i, j int }
    bfs := []pos{}
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 2 {
                bfs = append(bfs, pos{i, j})
            }
        }
    }

    t := 0
    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    for len(bfs) > 0 {
        sz := len(bfs)
        cnt := 0
        for c := 0; c < sz; c++ {
            cur := bfs[0]
            bfs = bfs[1:]
            for _, d := range dirs {
                x, y := cur.i+d[0], cur.j+d[1]
                if x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 1 {
                    grid[x][y] = 2
                    bfs = append(bfs, pos{x, y})
                    cnt++
                }
            }
        }
        if cnt > 0 {
            t++
        }
    }

    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 {
                return -1
            }
        }
    }
    return t
}
