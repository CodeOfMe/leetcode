// 51. N-Queens
package sol

func solveNQueens(n int) [][]string {
    // 用位掩码回溯，掩码位为 1 表示该位置仍可放置(与原 Python 的写法一致)。
    // left_diag 对应主对角线 i+j，right_diag 对应副对角线 n-1+i-j。
    result := [][]string{}
    board := make([][]byte, n)
    full := (1 << n) - 1
    var dfs func(i, leftDiag, rightDiag, col int)
    dfs = func(i, leftDiag, rightDiag, col int) {
        if i == n {
            sol := make([]string, n)
            for r := 0; r < n; r++ {
                sol[r] = string(board[r])
            }
            result = append(result, sol)
            return
        }
        for j := 0; j < n; j++ {
            if (col&(1<<j)) != 0 && (leftDiag&(1<<(i+j))) != 0 && (rightDiag&(1<<(n-1+i-j))) != 0 {
                // 放置皇后并把对应位置标记为不可用
                col ^= (1 << j)
                leftDiag ^= (1 << (i + j))
                rightDiag ^= (1 << (n - 1 + i - j))

                row := make([]byte, n)
                for c := 0; c < n; c++ {
                    if c == j {
                        row[c] = 'Q'
                    } else {
                        row[c] = '.'
                    }
                }
                board[i] = row
                dfs(i+1, leftDiag, rightDiag, col)

                // 回溯
                col ^= (1 << j)
                leftDiag ^= (1 << (i + j))
                rightDiag ^= (1 << (n - 1 + i - j))
            }
        }
    }
    dfs(0, (1<<(2*n))-1, (1<<(2*n))-1, full)
    return result
}
