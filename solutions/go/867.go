// 867. Transpose Matrix
package sol

// 矩阵转置：外层遍历列 j，内层遍历行 i，out[j][i] = A[i][j]
func transpose(A [][]int) [][]int {
    m, n := len(A), len(A[0])
    out := make([][]int, n)
    for j := 0; j < n; j++ {
        out[j] = make([]int, m)
        for i := 0; i < m; i++ {
            out[j][i] = A[i][j]
        }
    }
    return out
}
