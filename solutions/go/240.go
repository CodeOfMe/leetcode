// 240. Search a 2D Matrix II
package sol

func searchMatrix(matrix [][]int, target int) bool {
    // 只要任意一行包含目标值，矩阵即包含目标值
    for _, row := range matrix {
        for _, v := range row {
            if v == target {
                return true
            }
        }
    }
    return false
}
