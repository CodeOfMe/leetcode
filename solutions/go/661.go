// 661. Image Smoother
package sol

// 对每个像素取自身及邻域有效像素的平均值（向下取整）
func imageSmoother(M [][]int) [][]int {
    m, n := len(M), len(M[0])
    grid := make([][]int, m)
    for i := range grid {
        grid[i] = make([]int, n)
    }
    dx := [9]int{0, -1, 1, 0, 0, -1, -1, 1, 1}
    dy := [9]int{0, 0, 0, -1, 1, -1, 1, 1, -1}
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            sum, cnt := 0, 0
            for t := 0; t < 9; t++ {
                ni, nj := i+dx[t], j+dy[t]
                if ni >= 0 && ni < m && nj >= 0 && nj < n {
                    sum += M[ni][nj]
                    cnt++
                }
            }
            grid[i][j] = sum / cnt
        }
    }
    return grid
}
