// 1140. Stone Game II
package sol

func stoneGameII(A []int) int {
    n := len(A)
    // 从后向前累加，A[i] 表示从 i 开始剩余石子总数
    for i := n - 2; i >= 0; i-- {
        A[i] += A[i+1]
    }
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, n)
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }
    // dp(i,m)：当前玩家从 i 起、最多可拿 2m 堆时能拿到的最大分数
    var dp func(i, m int) int
    dp = func(i, m int) int {
        if i+2*m >= n {
            return A[i] // 可全拿
        }
        if memo[i][m] != -1 {
            return memo[i][m]
        }
        best := 1 << 30 // 对手的最小得分
        for x := 1; x <= 2*m; x++ {
            mm := m
            if x > mm {
                mm = x
            }
            v := dp(i+x, mm)
            if v < best {
                best = v
            }
        }
        memo[i][m] = A[i] - best
        return memo[i][m]
    }
    return dp(0, 1)
}
