// 598. Range Addition II
package sol

// maxCount 取所有操作中行列的最小值，返回其乘积
func maxCount(m int, n int, ops [][]int) int {
    if len(ops) == 0 {
        // 如果没有操作，返回整个矩阵的大小
        return m * n
    }
    minRow, minCol := ops[0][0], ops[0][1] // 操作中的最小行数和最小列数
    for _, op := range ops {
        if op[0] < minRow {
            minRow = op[0]
        }
        if op[1] < minCol {
            minCol = op[1]
        }
    }
    // 最大可能的小矩形个数为：最小行数 * 最小列数
    return minRow * minCol
}
