// 955. Delete Columns to Make Sorted II
package sol

func minDeletionSize(A []string) int {
    // 忠实还原 Python：cur 恒为等值，列需删除当且仅当该列自上而下非降被破坏
    m := len(A[0])
    res := 0
    for c := 0; c < m; c++ {
        for i := 0; i+1 < len(A); i++ {
            if A[i][c] > A[i+1][c] { // 该列破坏有序
                res++
                break
            }
        }
    }
    return res
}
