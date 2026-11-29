// 909. Snakes and Ladders
package sol

func snakesAndLadders(board [][]int) int {
    n := len(board)
    nn := n * n
    // 构建从下往上蛇形展开的线性表示，arr[sq] 给出该格对应的棋盘值
    arr := make([]int, nn+1)
    for i := 0; i < n; i++ {
        r := n - 1 - i
        for j := 0; j < n; j++ {
            col := j
            if i%2 != 0 {
                col = n - 1 - j
            }
            arr[i*n+1+j] = board[r][col]
        }
    }

    q := []int{1}
    seen := make([]bool, nn+1)
    moves := 0
    for len(q) > 0 {
        nw := []int{}
        for _, sq := range q {
            if sq == nn {
                return moves
            }
            for i := 1; i <= 6; i++ {
                nx := sq + i
                if nx <= nn && !seen[nx] {
                    seen[nx] = true
                    nxt := nx
                    if arr[nx] != -1 {
                        nxt = arr[nx]
                    }
                    nw = append(nw, nxt)
                }
            }
        }
        q = nw
        moves++
    }
    return -1
}
