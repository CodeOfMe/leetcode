// 1139. Largest 1-Bordered Square
package sol

func largest1BorderedSquare(A [][]int) int {
    m, n := len(A), len(A[0])
    // top[i][j]: 上方连续 1 的数量；left[i][j]: 左方连续 1 的数量
    top := make([][]int, m)
    left := make([][]int, m)
    for i := 0; i < m; i++ {
        top[i] = append([]int{}, A[i]...)
        left[i] = append([]int{}, A[i]...)
    }
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if A[i][j] != 0 {
                if i > 0 {
                    top[i][j] = top[i-1][j] + 1
                }
                if j > 0 {
                    left[i][j] = left[i][j-1] + 1
                }
            }
        }
    }
    // 倒序枚举边长 r，检查四条边是否都 >= r
    minMN := m
    if n < minMN {
        minMN = n
    }
    for r := minMN; r >= 1; r-- {
        for i := 0; i <= m-r; i++ {
            for j := 0; j <= n-r; j++ {
                mn := top[i+r-1][j]
                if top[i+r-1][j+r-1] < mn {
                    mn = top[i+r-1][j+r-1]
                }
                if left[i][j+r-1] < mn {
                    mn = left[i][j+r-1]
                }
                if left[i+r-1][j+r-1] < mn {
                    mn = left[i+r-1][j+r-1]
                }
                if mn >= r {
                    return r * r
                }
            }
        }
    }
    return 0
}
