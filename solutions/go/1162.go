// 1162. As Far from Land as Possible
package sol

// 多源 BFS：q 为当前层(编码 i*n+j)，逐层向外扩散，与 Python 一致
func maxDistance(grid [][]int) int {
    n := len(grid)
    var q []int
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 {
                q = append(q, i*n+j)
            }
        }
    }
    d := -1
    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    for len(q) > 0 && len(q) != n*n {
        var Q []int
        for _, cur := range q {
            i, j := cur/n, cur%n
            for k := 0; k < 4; k++ {
                x, y := i+dirs[k][0], j+dirs[k][1]
                if x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 0 {
                    grid[x][y] = 1
                    Q = append(Q, x*n+y)
                }
            }
        }
        q = Q
        d++
    }
    return d
}
