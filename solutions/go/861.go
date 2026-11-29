// 861. Score After Flipping Matrix
package sol

// 计算矩阵的最大可能分数：先把首列翻成全 1，再逐列取多数
func matrixScore(A [][]int) int {
    // 根据第一列翻转行，使首列全为 1
    for _, row := range A {
        if row[0] == 0 {
            for i := range row {
                row[i] = 1 - row[i]
            }
        }
    }
    m, n, sm := len(A), len(A[0]), 0
    // 每列取 1 与 0 的多数乘以位权累加
    for c := 0; c < n; c++ {
        cnt := 0
        for r := 0; r < m; r++ {
            cnt += A[r][c]
        }
        if m-cnt > cnt {
            cnt = m - cnt
        }
        sm += cnt << uint(n-c-1)
    }
    return sm
}
