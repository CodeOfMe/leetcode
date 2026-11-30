// 883. Projection Area of 3D Shapes
package sol

func projectionArea(grid [][]int) int {
    n := len(grid)
    top, front, side := 0, 0, 0
    // 顶视图：非零元素个数；前视图：每行最大值之和
    for i := 0; i < n; i++ {
        rowmax := 0
        for j := 0; j < n; j++ {
            if grid[i][j] != 0 {
                top++
            }
            if grid[i][j] > rowmax {
                rowmax = grid[i][j]
            }
        }
        front += rowmax
    }
    // 侧视图：每列最大值之和
    for j := 0; j < n; j++ {
        colmax := 0
        for i := 0; i < n; i++ {
            if grid[i][j] > colmax {
                colmax = grid[i][j]
            }
        }
        side += colmax
    }
    return top + front + side
}
