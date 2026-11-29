// 48. Rotate Image
package sol

func rotate(matrix [][]int) {
    // 顺时针旋转 90 度：等价于先转置，再左右翻转每一行。
    // 原 Python: matrix[:] = [[row[i] for row in matrix[::-1]] ...]
    n := len(matrix)
    // 转置
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            matrix[i][j], matrix[j][i] = matrix[j][i], matrix[i][j]
        }
    }
    // 每行水平翻转
    for i := 0; i < n; i++ {
        for a, b := 0, n-1; a < b; a, b = a+1, b-1 {
            matrix[i][a], matrix[i][b] = matrix[i][b], matrix[i][a]
        }
    }
}
