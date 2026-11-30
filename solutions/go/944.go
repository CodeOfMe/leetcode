// 944. Delete Columns to Sort
package sol

// 统计所有列中存在非递增情况的列数，即需要删除的最小列数
func minDeletionSize(A []string) int {
    cols := len(A[0])
    count := 0
    for j := 0; j < cols; j++ {
        for i := 1; i < len(A); i++ {
            if A[i][j] < A[i-1][j] {
                count++
                break
            }
        }
    }
    return count
}
