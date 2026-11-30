// 827. Making A Large Island
package sol

// 先给每个岛屿编号并统计面积（DFS 迭代避免深递归），再对每个水格尝试填成陆地，
// 合并其相邻的不同岛屿面积 +1，取最大。
func largestIsland827(grid [][]int) int {
    n := len(grid)
    lab := make([][]int, n)
    for i := range lab {
        lab[i] = make([]int, n)
    }
    cnt := make([]int, n*n+2)
    dx := []int{-1, 0, 1, 0}
    dy := []int{0, -1, 0, 1}

    curr := 0
    type cell struct{ x, y int }
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 && lab[i][j] == 0 {
                curr++
                stk := []cell{{i, j}}
                lab[i][j] = curr
                for len(stk) > 0 {
                    c := stk[len(stk)-1]
                    stk = stk[:len(stk)-1]
                    cnt[curr]++
                    for d := 0; d < 4; d++ {
                        nx, ny := c.x+dx[d], c.y+dy[d]
                        if nx >= 0 && nx < n && ny >= 0 && ny < n &&
                            grid[nx][ny] == 1 && lab[nx][ny] == 0 {
                            lab[nx][ny] = curr
                            stk = append(stk, cell{nx, ny})
                        }
                    }
                }
            }
        }
    }

    res := 0
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 {
                if cnt[lab[i][j]] > res {
                    res = cnt[lab[i][j]]
                }
            } else {
                adj := map[int]bool{}
                for d := 0; d < 4; d++ {
                    nx, ny := i+dx[d], j+dy[d]
                    if nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1 {
                        adj[lab[nx][ny]] = true
                    }
                }
                sum := 1
                for id := range adj {
                    sum += cnt[id]
                }
                if sum > res {
                    res = sum
                }
            }
        }
    }
    return res
}
