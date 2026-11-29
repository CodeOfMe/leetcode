// 983. Minimum Cost For Tickets
package sol

func mincostTickets(days []int, costs []int) int {
    daySet := map[int]bool{}
    for _, d := range days {
        daySet[d] = true
    }
    last := days[len(days)-1]
    dp := make([]int, 366)
    for i := 1; i <= last; i++ {
        if !daySet[i] {
            dp[i] = dp[i-1] // 非旅行日继承前一天
        } else {
            a := dp[i-1] + costs[0]
            b := dp[max983(0, i-7)] + costs[1]
            c := dp[max983(0, i-30)] + costs[2]
            dp[i] = min983(a, min983(b, c))
        }
    }
    return dp[last]
}

func max983(a, b int) int {
    if a > b {
        return a
    }
    return b
}
func min983(a, b int) int {
    if a < b {
        return a
    }
    return b
}
